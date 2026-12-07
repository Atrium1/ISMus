#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 The ISMus contributors
# SPDX-License-Identifier: GPL-3.0-or-later
"""Validate the ISMus bills of materials in hardware/bom/."""

import argparse
import csv
import datetime
import pathlib
import sys
import urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent
BOM_DIR = ROOT / "hardware" / "bom"
COLUMNS = ["ref", "part", "qty", "supplier", "url", "price_try", "price_date", "notes"]
TODO = "TODO(verify)"


def check_row(path: pathlib.Path, line: int, row: dict) -> list[str]:
    errors = []
    where = f"{path.name}:{line}"

    if not row["ref"] or not row["part"]:
        errors.append(f"{where}: ref and part are required")

    try:
        if int(row["qty"]) < 1:
            raise ValueError
    except ValueError:
        errors.append(f"{where}: qty must be a positive integer")

    if not row["supplier"]:
        errors.append(f"{where}: supplier is required (use {TODO} if unknown)")

    if row["url"] and not row["url"].startswith("https://"):
        errors.append(f"{where}: url must use https")

    if row["price_try"]:
        try:
            float(row["price_try"])
        except ValueError:
            errors.append(f"{where}: price_try must be a number")
        if not row["price_date"]:
            errors.append(f"{where}: price_try needs a price_date")

    if row["price_date"]:
        try:
            datetime.date.fromisoformat(row["price_date"])
        except ValueError:
            errors.append(f"{where}: price_date must be YYYY-MM-DD")

    return errors


def check_link(url: str) -> str | None:
    request = urllib.request.Request(url, method="GET", headers={"User-Agent": "ismus-bom-check"})
    try:
        with urllib.request.urlopen(request, timeout=20) as response:
            if response.status >= 400:
                return f"HTTP {response.status}"
    except Exception as exc:  # noqa: BLE001 - report any network failure
        return str(exc)
    return None


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--links", action="store_true", help="also check that URLs respond")
    args = parser.parse_args()

    errors: list[str] = []
    warnings: list[str] = []
    totals: dict[str, float] = {}

    for path in sorted(BOM_DIR.glob("*.csv")):
        with path.open(newline="", encoding="utf-8") as handle:
            reader = csv.DictReader(handle)
            if reader.fieldnames != COLUMNS:
                errors.append(f"{path.name}: header must be {','.join(COLUMNS)}")
                continue
            total = 0.0
            for line, row in enumerate(reader, start=2):
                errors.extend(check_row(path, line, row))
                if TODO in row["supplier"]:
                    warnings.append(f"{path.name}:{line}: {row['ref']} supplier not verified")
                if row["price_try"]:
                    try:
                        total += float(row["price_try"]) * int(row["qty"])
                    except ValueError:
                        pass
                if args.links and row["url"]:
                    problem = check_link(row["url"])
                    if problem:
                        warnings.append(f"{path.name}:{line}: {row['url']} -> {problem}")
            totals[path.name] = total

    for warning in warnings:
        print(f"warning: {warning}")
    for name, total in totals.items():
        print(f"{name}: known total {total:,.2f} TRY")
    for error in errors:
        print(f"error: {error}", file=sys.stderr)
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
