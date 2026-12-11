"""DIAGNOSTIC branch only: summarise a Process Monitor log of the test's temporary files.

Usage: procmon_summary.py <log.pml> <out-dir>

Writes events.csv (every event captured, the capture filtered to the test's temporary directories) and summary.txt:
the processes that touched those files, by operation, and around every failed operation the events on the same file
within 300 ms, by any process.
"""

import collections
import csv
import pathlib
import sys

from procmon_parser import ProcmonLogsReader
from procmon_parser.consts import get_error_message

WINDOW = 300 * 10_000  # 300 ms in FILETIME units (100 ns)
FAILURES = ("ACCESS DENIED", "SHARING VIOLATION", "DELETE PENDING")


def main() -> None:
    pml = pathlib.Path(sys.argv[1])
    out = pathlib.Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)

    rows = []
    with pml.open("rb") as f:
        for event in ProcmonLogsReader(f, should_get_stacktrace=False, should_get_details=True):
            rows.append(
                {
                    "time": event.date_filetime,
                    "process": event.process.process_name,
                    "pid": event.process.pid,
                    "tid": event.tid,
                    "operation": event.operation,
                    "path": event.path,
                    "result": get_error_message(event.result),
                    "details": "; ".join(f"{k}: {v}" for k, v in (event.details or {}).items()),
                    "image": event.process.image_path,
                    "command": event.process.command_line,
                }
            )
    rows.sort(key=lambda r: r["time"])

    with (out / "events.csv").open("w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(f, fieldnames=list(rows[0].keys()) if rows else ["time"])
        writer.writeheader()
        writer.writerows(rows)

    lines = [f"{len(rows)} events"]
    by_process = collections.Counter((r["process"], r["image"], r["operation"]) for r in rows)
    lines.append("\n== Operations on the test's files, by process ==")
    for (process, image, operation), count in sorted(by_process.items()):
        lines.append(f"{count:8}  {process}  {operation}  [{image}]")

    failed = [r for r in rows if any(f in r["result"].upper() for f in FAILURES)]
    lines.append(f"\n== {len(failed)} failed operations, each with the events on its file within 300 ms ==")
    for fail in failed:
        target = fail["path"].lower()
        lines.append(f"\n-- {fail['process']} {fail['pid']} {fail['operation']} {fail['path']} -> {fail['result']}")
        lines.append(f"   {fail['details']}")
        for r in rows:
            if abs(r["time"] - fail["time"]) <= WINDOW and r["path"].lower() == target:
                delta = (r["time"] - fail["time"]) / 10_000
                lines.append(
                    f"   {delta:+9.3f} ms  {r['process']} {r['pid']}/{r['tid']}  {r['operation']}  {r['result']}"
                    f"  {r['details']}"
                )
    (out / "summary.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines[:200]))


if __name__ == "__main__":
    main()
