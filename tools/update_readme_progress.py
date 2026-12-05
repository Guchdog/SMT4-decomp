"""Refresh the README's ledger snapshot without compiling game code."""

import csv
from pathlib import Path


START_MARKER = "<!-- progress:start -->"
END_MARKER = "<!-- progress:end -->"


def update_readme(readme: Path, ledger: Path) -> bool:
    with readme.open(encoding="utf-8", newline="") as stream:
        original = stream.read()
    if original.count(START_MARKER) != 1 or original.count(END_MARKER) != 1:
        raise ValueError("README must contain one pair of progress markers")
    before, _, content = original.partition(START_MARKER)
    old_progress, end, after = content.partition(END_MARKER)
    if not end:
        raise ValueError("README progress markers are out of order")

    with ledger.open(encoding="utf-8", newline="") as stream:
        functions = [
            row["status"].strip()
            for row in csv.DictReader(stream)
            if row["category"].strip() != "raw_span"
        ]
    if not functions:
        raise ValueError("Function ledger contains no callable entries")

    total = len(functions)
    count = functions.count("non_matching")
    progress = (
        f"**Functions classified as `non_matching`: {100 * count / total:.2f}%**"
        f" ({count:,} / {total:,})."
    )
    newline = "\r\n" if old_progress.startswith("\r\n") else "\n"
    updated = f"{before}{START_MARKER}{newline}{progress}{newline}{END_MARKER}{after}"
    if updated == original:
        return False

    with readme.open("w", encoding="utf-8", newline="") as stream:
        stream.write(updated)
    return True


if __name__ == "__main__":
    root = Path(__file__).resolve().parent.parent
    update_readme(root / "README.md", root / "config/functions.csv")
