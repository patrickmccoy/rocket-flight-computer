"""Command entry points. Each one is a stub until its milestone lands."""

import argparse
import sys


def _not_implemented(name: str, description: str, milestone: int) -> int:
    argparse.ArgumentParser(prog=name, description=description).parse_known_args()
    print(f"{name}: not implemented yet (milestone {milestone})", file=sys.stderr)
    return 1


def download() -> int:
    return _not_implemented("rfc-download", "Pull flight logs from the board.", 3)


def decode() -> int:
    return _not_implemented("rfc-decode", "Decode a flight log to CSV or Parquet.", 3)


def plot() -> int:
    return _not_implemented("rfc-plot", "Plot a decoded flight.", 4)


def compare() -> int:
    return _not_implemented("rfc-compare", "Overlay a flight on an OpenRocket export.", 4)
