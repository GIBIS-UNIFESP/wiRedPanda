#!/usr/bin/env python3
# Copyright 2015 - 2026, GIBIS-Unifesp and the wiRedPanda contributors
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the exception inventory against the sources.

Every throw site, every ``catch`` and every ``guardedSlot()`` use in the application's and the MCP server's C++ sources
has a row, by file and line, in the matching table of .claude/EXCEPTION_INVENTORY.md, and every row names such a site.
A new site is classified there in the commit that adds it, and one that moves takes its row along. Comments, string
literals and macro definitions are not sites.

Usage:
    python3 Scripts/check_exception_inventory.py [--inventory PATH]

Exits 1, listing each difference, when the two disagree.
"""

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INVENTORY = ROOT / ".claude" / "EXCEPTION_INVENTORY.md"
SOURCE_DIRS = ("App", "MCP/Server")
SOURCE_SUFFIXES = (".cpp", ".h", ".hpp", ".cc", ".cxx", ".mm", ".inl")

# The heading of each table of the inventory, and the code of the sites it holds. A PANDACEPTION not thrown where it is
# built is a site as well, and so is each standard function that throws a stored or the current exception.
TABLES = {
    "Throw sites": re.compile(
        r"\bthrow\b|\bPANDACEPTION(?:_WITH_CONTEXT|_LITERAL)?\s*\("
        r"|\b(?:rethrow_exception|throw_with_nested|rethrow_if_nested)\s*\("
    ),
    "Catch sites": re.compile(r"\bcatch\s*\("),
    "`guardedSlot()` uses": re.compile(r"\bguardedSlot\s*(?:<[^;{}\n]*>\s*)?\("),
}
ROW = re.compile(r"^\| `([^`]+:\d+)` \|", re.MULTILINE)

# What is not code, longest forms first: a raw string, comments, a string, a character (not a digit separator), and a
# macro's definition with its continued lines
NOT_CODE = re.compile(
    r'\bR"(?P<delimiter>[^()\s\\]*)\(.*?\)(?P=delimiter)"'
    r"|//[^\n]*|/\*.*?\*/"
    r'|"(?:\\.|[^"\\\n])*"'
    r"|(?<![0-9A-Za-z])'(?:\\.|[^'\\\n])+'"
    r"|^[ \t]*#[ \t]*define\b(?:\\\n|[^\n])*",
    re.DOTALL | re.MULTILINE,
)


def code_of(text):
    """Return the C++ source *text* with what is not code taken out, its line breaks kept."""
    return NOT_CODE.sub(lambda match: " " + "\n" * match.group().count("\n"), text)


def source_sites():
    """Return the ``path:line`` sites of the sources, by table."""
    sites = {table: set() for table in TABLES}
    for directory in SOURCE_DIRS:
        for path in (ROOT / directory).rglob("*"):
            if path.suffix not in SOURCE_SUFFIXES or not path.is_file():
                continue
            code = code_of(path.read_text(encoding="utf-8"))
            for table, pattern in TABLES.items():
                for match in pattern.finditer(code):
                    line = code.count("\n", 0, match.start()) + 1
                    sites[table].add(f"{path.relative_to(ROOT).as_posix()}:{line}")
    return sites


def inventory_rows(inventory):
    """Return the ``path:line`` rows of the file *inventory*, in order, by table."""
    sections = re.split(r"^## (.*)\n", inventory.read_text(encoding="utf-8"), flags=re.MULTILINE)
    headings, bodies = sections[1::2], sections[2::2]
    for table in TABLES:
        if headings.count(table) != 1:
            raise SystemExit(f"{inventory}: expected one table '{table}'")
    return {heading: ROW.findall(body) for heading, body in zip(headings, bodies, strict=True) if heading in TABLES}


def by_line(site):
    """Order ``path:line`` sites by path, then by line number."""
    path, line = site.rsplit(":", 1)
    return path, int(line)


def main():
    """Compare the sources with the inventory and report every difference."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--inventory", type=Path, default=INVENTORY, help="the inventory to check")
    args = parser.parse_args()

    sites = source_sites()
    problems = []
    for table, rows in inventory_rows(args.inventory).items():
        found, listed = sites[table], set(rows)
        problems += [f"{site}: no row in '{table}'" for site in sorted(found - listed, key=by_line)]
        problems += [f"{row}: a row of '{table}' with no such site" for row in sorted(listed - found, key=by_line)]
        repeated = [row for row in listed if rows.count(row) > 1]
        problems += [f"{row}: more than one row in '{table}'" for row in sorted(repeated, key=by_line)]
    if problems:
        print("\n".join(problems))
        print("Classify each new site in the inventory, and move or remove the rows of those that moved or went.")
        return 1
    print("Every site has its row: " + ", ".join(f"{len(sites[table])} {table}" for table in TABLES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
