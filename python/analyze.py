"""
Reads the results.csv / faults.csv produced by the C++ pipeline
and prints a short summary report.

This is intentionally simple (stdlib csv only, no pandas) so it
runs with zero setup. Swap in pandas/matplotlib once you want
charts -- the CSV contract (results.csv, faults.csv) stays the
same either way, which is the point of splitting engine (C++)
from analysis (Python).

Usage:
    python3 analyze.py [results.csv] [faults.csv]
"""

import csv
import sys
from collections import Counter


def load_rows(path):
    with open(path, newline="") as f:
        return list(csv.DictReader(f))


def summarize(results_path="results.csv", faults_path="faults.csv"):
    results = load_rows(results_path)
    faults = load_rows(faults_path)

    status_counts = Counter(row["status"] for row in results)
    fault_reason_counts = Counter(row["reason"] for row in faults)

    print(f"Samples: {len(results)}")
    for status, count in sorted(status_counts.items()):
        print(f"  {status}: {count}")

    print(f"\nFaults: {len(faults)}")
    for reason, count in fault_reason_counts.most_common():
        print(f"  {count}x  {reason}")

    flagged_ids = [row["sample_id"] for row in results if row["status"] == "Flagged"]
    if flagged_ids:
        print(f"\nFlagged sample IDs: {', '.join(flagged_ids)}")


if __name__ == "__main__":
    results_arg = sys.argv[1] if len(sys.argv) > 1 else "results.csv"
    faults_arg = sys.argv[2] if len(sys.argv) > 2 else "faults.csv"
    summarize(results_arg, faults_arg)
