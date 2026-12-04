"""Export the frozen 2021 pass5 TI-to-motor calibration as half-open integer intervals."""

import argparse
import csv
import hashlib
import json
from pathlib import Path


# These identify the reviewed calibration and the original, uncompressed motor log.
CLOCK_SHA256 = "7e2aef5f3a27488d713e41faaae559fda70146d343abfbcab4f34ee93f4a573f"
MOTOR_SHA256 = "bfdd561c4d8a6f9003e9bc2cd5f82b20c6b0e9005217e9a448a0084bca3de106"


def intervals(clock):
    start, end = clock["start"], clock["end"]
    yield start["ti_low_ns"], start["ti_high_ns"], "guard"
    begin = start["ti_high_ns"]
    nominal = clock["start_flag"]
    for edge in clock["transitions"]:
        yield begin, edge["ti_low_ns"], "nominal" if nominal else "off"
        yield edge["ti_low_ns"], edge["ti_high_ns"], "guard"
        begin = edge["ti_high_ns"]
        nominal = edge["flag_after"]

    # Both inclusive run-end bounds are converted to half-open integer intervals.
    yield begin, end["ti_low_ns"] + 1, "nominal" if nominal else "off"
    yield end["ti_low_ns"] + 1, end["ti_high_ns"] + 1, "guard"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("clock", type=Path, help="frozen clock_transitions.json")
    parser.add_argument("output", type=Path, help="destination CSV")
    args = parser.parse_args()
    content = args.clock.read_bytes()
    if hashlib.sha256(content).hexdigest() != CLOCK_SHA256:
        parser.error("input does not match the frozen pass5 clock calibration")
    calibration = json.loads(content)
    if calibration["csv_sha256"] != MOTOR_SHA256:
        parser.error("input refers to a different motor log")

    rows = []
    for run, clock in sorted(calibration["runs"].items(), key=lambda item: int(item[0])):
        for begin, end, state in intervals(clock):
            if not 0 <= begin < end:
                raise ValueError(f"Invalid interval for run {run}: [{begin}, {end})")
            rows.append((run, begin, end, state))

    with args.output.open("w", newline="") as stream:
        stream.write("# hpstr-svt-timing-v1\n")
        writer = csv.writer(stream, lineterminator="\n")
        writer.writerow(["run", "begin_ti_ns", "end_ti_ns_exclusive", "state"])
        writer.writerows(rows)


if __name__ == "__main__":
    main()
