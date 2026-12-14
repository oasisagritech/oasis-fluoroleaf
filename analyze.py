"""Fv/Fm from a FluoroLeaf log, after subtracting the blank (black tile) reading.

    python analyze.py run00001.csv --blank-row 0
"""
import argparse
import csv


def ratio(fo, fm, blank_fo=0.0, blank_fm=0.0):
    """(Fm - Fo) / Fm on leak-corrected values, or None if the reading cannot support it."""
    fo, fm = fo - blank_fo, fm - blank_fm
    if fo <= 0 or fm <= fo:
        return None
    return (fm - fo) / fm


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("--blank-row", type=int, default=0, help="data row holding the black-tile reading")
    args = ap.parse_args()
    with open(args.log, newline="") as f:
        rows = list(csv.DictReader(f))
    blank = rows[args.blank_row]
    bo, bm = float(blank["fo"] or 0), float(blank["fm"] or 0)
    for i, r in enumerate(rows):
        if i == args.blank_row:
            continue
        value = ratio(float(r["fo"]), float(r["fm"]), bo, bm) if r["status"] == "ok" else None
        print(r["utc_ms"], r["status"], "" if value is None else f"{value:.3f}")


if __name__ == "__main__":
    main()
