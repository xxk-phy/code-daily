"""Minimal runnable demo: greet the user a few times with the current date."""

from __future__ import annotations

import argparse
from datetime import date


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description="Say hello, a few times.")
    parser.add_argument("-n", "--name", default="world", help="who to greet")
    parser.add_argument("-t", "--times", type=int, default=1, help="how many times")
    return parser


def main() -> int:
    args = build_parser().parse_args()
    if args.times < 1:
        print("--times must be >= 1")
        return 2

    today = date.today().isoformat()
    for i in range(1, args.times + 1):
        print(f"[{i}] Hello, {args.name}! ({today})")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
