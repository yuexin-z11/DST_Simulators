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
from matplotlib.ticker import FuncFormatter

THRESHOLDS = (75, 90)


def first_above(counts, coverage, threshold):
    """First vector count whose coverage is strictly above the threshold."""
    for count, value in zip(counts, coverage):
        if value > threshold:
            return count, value
    return None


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

        # Coverage only changes when a vector detects a new fault, so a step
        # line shows it exactly instead of drawing slopes between points.
        ax.step(counts, coverage, where="post", color="tab:blue", linewidth=1.6)

        # Dashed threshold lines, labelled at the right edge, and a marker at
        # the first vector that goes above each one. The 75% label sits below
        # right of its point and the 90% label above left, so the two never
        # collide when the crossings are close together (as on s27).
        label_offsets = {75: ((6, -12), "left"), 90: ((-6, 6), "right")}
        for threshold in THRESHOLDS:
            ax.axhline(threshold, linestyle="--", color="gray", linewidth=0.9)
            ax.text(counts[-1], threshold + 1, f"{threshold}%", color="gray",
                    ha="right", va="bottom", fontsize=8)
            hit = first_above(counts, coverage, threshold)
            if hit is not None:
                offset, align = label_offsets[threshold]
                ax.plot(*hit, "o", color="tab:red", markersize=5, zorder=3)
                ax.annotate(f">{threshold}%: {hit[0]} vectors", hit, xytext=offset,
                            textcoords="offset points", ha=align, fontsize=8,
                            color="tab:red")

        # Log scale: coverage rises within the first ~50 vectors, then
        # creeps toward 100% over the rest of the run. Plain tick labels
        # (1, 10, 100, 1000) read more easily than powers of ten.
        ax.set_xscale("log")
        ax.xaxis.set_major_formatter(FuncFormatter(lambda x, _: f"{x:g}"))
        ax.set_xlim(1, counts[-1])
        ax.set_ylim(0, 105)  # Leave room so the 100% level is not hidden by the frame.
        ax.grid(True, which="major", color="0.9", linewidth=0.6)
        ax.set_axisbelow(True)

        ax.set_xlabel("Number of random vectors applied")
        ax.set_ylabel("Fault coverage (%)")
        ax.set_title(f"{name}: final coverage {coverage[-1]:.1f}% after {counts[-1]} vectors",
                     fontsize=10)

        out = Path(path).with_suffix(".png")
        fig.savefig(out, dpi=150, bbox_inches="tight")
        plt.close(fig)
        print("wrote", out)


if __name__ == "__main__":
    main()
