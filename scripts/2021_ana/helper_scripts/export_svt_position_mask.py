#!/usr/bin/env python3
"""Regenerate the 2021 preselection mask from the distributed motor/DAQ calibration."""
import argparse
import csv
import json
from pathlib import Path

PADDING_NS = 10_000_000_000


def classify_spans(edges):
    """Return physical state and padded veto on half-open integer spans."""
    first, last = edges[0], edges[-1]
    start, stop = first["low_ns"], last["high_ns"] + 1
    definite = []
    padded = []
    for i, (left, right) in enumerate(zip(edges, edges[1:])):
        state = left["following"]
        if state not in ("nominal", "off"):
            raise ValueError("a start or transition must specify the following motor state")
        # At run end the calibrated lower bound is the last unguarded nanosecond.
        at_end = int(i == len(edges) - 2)
        definite.append((left["high_ns"], right["low_ns"] + at_end, state))
        if state == "off":
            padded.append((max(start, left["low_ns"] - PADDING_NS),
                           min(stop, right["high_ns"] + at_end + PADDING_NS)))
    cuts = sorted({start, stop} | {b for span in definite + padded for b in span[:2] if start <= b <= stop})
    rows = []
    for begin, end in zip(cuts, cuts[1:]):
        states = [state for low, high, state in definite if low <= begin < high]
        if len(states) > 1:
            raise ValueError("calibration has overlapping definite states")
        state = states[0] if states else "guard"
        veto = int(any(low <= begin < high for low, high in padded))
        if state == "off" and not veto:
            raise ValueError("calibration left a confirmed off interval outside the veto")
        if rows and rows[-1][2:] == (state, veto):
            rows[-1] = (rows[-1][0], end, state, veto)
        else:
            rows.append((begin, end, state, veto))
    return rows


def export(calibration, output):
    runs = json.loads(calibration.read_text())["runs"]
    rows = []
    for run_string, item in sorted(runs.items(), key=lambda entry: int(entry[0])):
        run = int(run_string)
        fallback = item["default_state"]
        veto = item["default_veto"]
        edges = item["edges"]
        if run < 1 or veto not in (0, 1) or fallback not in {"off", "outside_support", "uncalibrated"}:
            raise ValueError(f"invalid run default for {run}")
        if (fallback != "outside_support" and not veto) or bool(edges) != (fallback == "outside_support"):
            raise ValueError(f"run default conflicts with timed coverage for {run}")
        rows.append((run, "*", "*", fallback, veto))
        if edges:
            if len(edges) < 2 or any(e["low_ns"] < 0 or e["high_ns"] < e["low_ns"] for e in edges):
                raise ValueError(f"invalid calibration edges for {run}")
            if any(right["low_ns"] < left["low_ns"] for left, right in zip(edges, edges[1:])):
                raise ValueError(f"unsorted calibration edges for {run}")
            rows.extend((run, *span) for span in classify_spans(edges))
    with output.open("w", newline="") as stream:
        stream.write("# hpstr-svt-position-v2\n")
        writer = csv.writer(stream, lineterminator="\n")
        writer.writerow(["run", "begin_ti_ns", "end_ti_ns_exclusive", "state", "veto"])
        writer.writerows(rows)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("calibration", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    export(args.calibration, args.output)
