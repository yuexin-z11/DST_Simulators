"""Plot fault coverage against the number of applied random vectors.

Usage: python3 p2/scripts/plot_coverage.py p2/results/*_coverage.csv
Writes one PNG next to each CSV produced by random_coverage.
"""
import csv
import sys
from pathlib import Path

import matplotlib
matplotlib.use("Agg")  # Write files only; no display window is needed.
import matplotlib.pyplot as plt


def main():
    for path in sys.argv[1:]:
        counts, coverage = [], []
        with open(path) as f:
            for row in csv.DictReader(f):
                counts.append(int(row["vectors"]))
                coverage.append(float(row["coverage_percent"]))

        # "p2/results/s27_coverage.csv" -> "s27"
        name = Path(path).stem.replace("_coverage", "")

        fig, ax = plt.subplots(figsize=(6, 3.5))
        ax.plot(counts, coverage)

        # Dashed reference lines at the two thresholds the brief asks about.
        ax.axhline(75, linestyle="--", color="gray", linewidth=1)
        ax.axhline(90, linestyle="--", color="gray", linewidth=1)

        # Log scale: coverage rises within the first ~50 vectors, then
        # creeps toward 100% over the rest of the run.
        ax.set_xscale("log")
        ax.set_xlabel("Number of random vectors applied")
        ax.set_ylabel("Fault coverage (%)")
        ax.set_title(name)
        ax.set_ylim(0, 100)

        out = Path(path).with_suffix(".png")
        fig.savefig(out, dpi=150, bbox_inches="tight")
        plt.close(fig)
        print("wrote", out)


if __name__ == "__main__":
    main()
