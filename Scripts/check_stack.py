#!/usr/bin/env python3
"""Check that every branch of the wiRedPanda stack sits on its declared parent.

For each (branch, parent) pair in STACK the checks are:
  1. parent is an ancestor of branch, and the fork point is parent's current tip
     (a branch built on an old parent fails here). The documents' branch moves on
     while the plans run, so a branch may sit on an earlier commit of it, provided
     the commits since then change nothing outside .claude/;
  2. no commit in parent..branch has the same patch as a commit already on the
     parent side (a ported copy means the branch is on the wrong base);
  3. no commit in parent..branch is empty;
  4. no conflict marker is added by the branch.

Usage: python3 check_stack.py [--repo PATH]
Exit status 0 when every pair passes, 1 otherwise.
"""

import argparse
import subprocess
import sys

# Stack order. Each branch must sit on the parent named here.
# The first entry's parent is master.
STACK = [
    ("master", None),
    ("00-plans", "master"),
    ("01-characterization", "00-plans"),
    ("02-master-fixes", "01-characterization"),
    ("02a-qt-floor", "02-master-fixes"),
    ("02b-qt-ceiling", "02a-qt-floor"),
    ("02c-exception-boundaries", "02b-qt-ceiling"),
    ("03-element-model", "02c-exception-boundaries"),
    ("04-element-presentation", "03-element-model"),
    ("05-ics-and-format", "04-element-presentation"),
    ("06-semantics", "05-ics-and-format"),
]

# The branch that holds the documents, and the directory they are in.
DOCUMENTS_BRANCH = "00-plans"
DOCUMENTS_DIR = ".claude/"

MARKER = ("<<<<<<< ", ">>>>>>> ", "=======")


def git(repo, *args, check=True):
    """Run git in repo and return its stdout; raise on a failure unless check is false."""
    result = subprocess.run(
        ["git", "-C", repo, *args],
        capture_output=True,
        text=True,
        check=False,
    )
    if check and result.returncode != 0:
        raise RuntimeError(f"git {' '.join(args)}: {result.stderr.strip()}")
    return result.stdout


def rev(repo, name):
    """Return the commit name resolves to, or an empty string when it does not exist."""
    return git(repo, "rev-parse", "--verify", "-q", f"{name}^{{commit}}", check=False).strip()


def moved_on_in_documents_only(repo, fork, parent, p_sha):
    """Whether parent is the documents' branch and changed only documents since fork."""
    if parent != DOCUMENTS_BRANCH or not fork:
        return False
    changed = git(repo, "log", "--format=", "--name-only", f"{fork}..{p_sha}").split("\n")
    return all(path.startswith(DOCUMENTS_DIR) for path in changed if path)


def check_pair(repo, branch, parent):
    """Return the problems that keep branch from sitting on parent, or an empty list."""
    problems = []
    b_sha = rev(repo, branch)
    p_sha = rev(repo, parent)
    if not b_sha:
        return [f"branch {branch} does not exist"]
    if not p_sha:
        return [f"parent {parent} does not exist"]

    base = p_sha
    ancestor = subprocess.run(["git", "-C", repo, "merge-base", "--is-ancestor", p_sha, b_sha]).returncode == 0
    if not ancestor:
        fork = git(repo, "merge-base", parent, branch, check=False).strip()
        if moved_on_in_documents_only(repo, fork, parent, p_sha):
            base = fork
        else:
            problems.append(
                f"{branch} is not stacked on {parent}: {parent} tip {p_sha[:10]} is not an ancestor "
                f"(fork point {fork[:10] or 'none'})"
            )

    # 2. commits of the branch already present on the parent side, by patch.
    cherry = git(repo, "cherry", parent, branch, check=False).splitlines()
    copies = [line.split()[1] for line in cherry if line.startswith("-")]
    if copies:
        problems.append(
            f"{branch} carries {len(copies)} commit(s) whose patch already exists on {parent} (first: {copies[0][:10]})"
        )

    commits = git(repo, "rev-list", "--no-merges", f"{base}..{b_sha}", check=False).split()

    # 3. empty commits.
    empty = []
    for sha in commits:
        if (
            subprocess.run(
                ["git", "-C", repo, "diff-tree", "--quiet", "--no-commit-id", "-r", f"{sha}^", sha]
            ).returncode
            == 0
        ):
            empty.append(sha)
    if empty:
        problems.append(f"{branch} has {len(empty)} empty commit(s) (first: {empty[0][:10]})")

    # 4. conflict markers added by the branch.
    diff = git(repo, "diff", "--unified=0", base, b_sha, check=False)
    markers = [line for line in diff.splitlines() if line.startswith("+") and line[1:].startswith(MARKER)]
    if markers:
        problems.append(f"{branch} adds {len(markers)} conflict marker line(s)")

    return problems


def main():
    """Check every pair of the stack, print the result, and return the exit status."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--repo", default=".", help="repository to check")
    args = parser.parse_args()

    failures = 0
    for branch, parent in STACK:
        if parent is None:
            print(f"ok    {branch} (base)")
            continue
        problems = check_pair(args.repo, branch, parent)
        if problems:
            failures += len(problems)
            print(f"FAIL  {branch} on {parent}")
            for problem in problems:
                print(f"      - {problem}")
        else:
            count = git(args.repo, "rev-list", "--count", f"{parent}..{branch}").strip()
            print(f"ok    {branch} on {parent} ({count} commits)")

    if failures:
        print(f"\n{failures} problem(s); the stack is not correctly stacked")
        return 1
    print("\nthe stack is correctly stacked")
    return 0


if __name__ == "__main__":
    sys.exit(main())
