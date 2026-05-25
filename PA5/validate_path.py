#!/usr/bin/env python3
import re
import sys


def read_river(filename):
    with open(filename, "r", encoding="utf-8") as fp:
        first = fp.readline().split()
        rows = int(first[0])
        cols = int(first[1])
        existing = set()
        for row in range(rows - 1):
            line = fp.readline().strip()
            for col, value in enumerate(line):
                if value == "1":
                    existing.add((row, col, row + 1, col, "V"))
    return rows, cols, existing


def read_path(filename):
    boards = []
    pattern = re.compile(r"^\((-?\d+),(-?\d+)\)\((-?\d+),(-?\d+)\)$")
    with open(filename, "r", encoding="utf-8") as fp:
        for line_number, line in enumerate(fp, 1):
            line = line.strip()
            match = pattern.match(line)
            if match is None:
                raise ValueError(f"{filename}:{line_number}: bad board format")
            r1, c1, r2, c2 = (int(value) for value in match.groups())
            if r1 == r2 and c2 == c1 + 1:
                board_type = "H"
            elif c1 == c2 and r2 == r1 + 1:
                board_type = "V"
            else:
                raise ValueError(f"{filename}:{line_number}: invalid board coordinates")
            boards.append((r1, c1, r2, c2, board_type))
    return boards


def read_turns(filename):
    with open(filename, "r", encoding="utf-8") as fp:
        return [int(line) for line in fp if line.strip()]


def endpoints(board):
    return {(board[0], board[1]), (board[2], board[3])}


def count_turns(path, existing):
    turns = 0
    for previous, current in zip(path, path[1:]):
        if len(endpoints(previous) & endpoints(current)) != 1:
            raise ValueError("adjacent boards do not share exactly one endpoint")
        if current in existing:
            continue
        if previous[4] != current[4]:
            turns += 1
            continue
        raise ValueError("moved to a non-existing board without a 90-degree turn")
    return turns


def validate(input_file, path_file, turns_file):
    rows, cols, existing = read_river(input_file)
    path = read_path(path_file)
    turns = read_turns(turns_file)

    if len(turns) != rows:
        raise ValueError("turns output has wrong number of rows")
    if not path:
        raise ValueError("path is empty")
    if len(set(path)) != len(path):
        raise ValueError("path contains a repeated board position")
    if path[0][4] != "H" or path[0][1] != -1 or path[0][3] != 0:
        raise ValueError("path does not start from the left bank")
    if path[-1][4] != "H" or path[-1][1] != cols - 1 or path[-1][3] != cols:
        raise ValueError("path does not end at the right bank")

    start_row = path[0][0]
    if start_row < 0 or start_row >= rows:
        raise ValueError("path starts at an invalid row")

    path_turns = count_turns(path, existing)
    if path_turns != min(turns):
        raise ValueError(f"path has {path_turns} turns, expected {min(turns)}")


def main(argv):
    if len(argv) != 4:
        print("usage: validate_path.py input_file out1 out2", file=sys.stderr)
        return 2
    try:
        validate(argv[1], argv[2], argv[3])
    except ValueError as error:
        print(f"validation failed: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
