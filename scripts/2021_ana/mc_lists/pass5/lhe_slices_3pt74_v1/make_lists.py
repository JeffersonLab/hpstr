#!/usr/bin/env python3
"""(Re)build the per-piece file lists of the 3.74 GeV mass-sliced LHE production from its manifest.

Reads the production CSV (one row per hpstr ntuple), keeps the rows whose ntuple exists, writes
<process>_<piece>.list next to this script and copies the kept rows to hpstr_files.csv, which is
the input for the stitching weights (see README.md). Rerun when more ntuples are produced:

    python3 make_lists.py [--csv /path/to/hpstr_files.csv]
"""
import argparse
import collections
import csv
import os
from pathlib import Path

DEFAULT_CSV = "/sdf/data/hps/users/mgignac/run/lhe_slices_3pt74_v1/downstream/hpstr_files.csv"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--csv", default=DEFAULT_CSV)
    args = ap.parse_args()
    here = Path(__file__).resolve().parent

    with open(args.csv) as f:
        reader = csv.DictReader(f)
        fields = reader.fieldnames
        rows = list(reader)
    kept = [r for r in rows if os.path.isfile(r["ntuple"])]
    if len(kept) != len(rows):
        print(f"skipping {len(rows) - len(kept)} rows whose ntuple does not exist")

    pieces = collections.defaultdict(list)
    for r in kept:
        pieces[(r["process"], r["piece"])].append(r["ntuple"])

    for old in here.glob("*.list"):
        old.unlink()
    for (proc, piece), files in sorted(pieces.items()):
        (here / f"{proc}_{piece}.list").write_text("\n".join(sorted(files)) + "\n")
        print(f"{proc}_{piece}.list: {len(files)} files")

    with open(here / "hpstr_files.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        w.writerows(kept)
    print(f"hpstr_files.csv: {len(kept)} rows")


if __name__ == "__main__":
    main()
