"""Exact stress tests, not used for completeness of the main proof."""

from itertools import combinations, permutations
from collections import Counter
from fractions import Fraction as F
from math import prod

edges = list(combinations(range(5), 2))


def det(w):
    c = Counter()
    for p in permutations(range(5)):
        a = tuple(
            sorted(
                w[edges.index(tuple(sorted((i, j))))] for i, j in enumerate(p) if i != j
            )
        )
        c[a] += (-1) ** (len(a) + sum(p[i] > p[j] for i, j in edges))
    return c


def assess(w, index):
    c = det(w)
    w2 = [w[i] for i in index]
    c.subtract(det(w2))
    statuses = []
    for d in [3, 4, 5]:
        for marked in (False, True):
            pos, neg = set(), set()
            actual = Counter()
            for a, b in c.items():
                if not b or len(a) != d:
                    continue
                for k in a if marked else (0,):
                    freq = sum(a) - 2 * k
                    (pos if b > 0 else neg).add(freq)
                    actual[freq] += F(b, prod(a))
            statuses.append((len(pos ^ neg), sum(bool(x) for x in actual.values())))
    print("unmatched frequencies and exact nonzero weighted coefficients", statuses)
    return statuses


w = [15, 11, 9, 13, 10, 12, 10, 12, 14, 14]
index = list(map(int, "0123457869"))
q = assess(w, index)
assert all(s == 0 and n > 0 for s, n in q[:4])
assert q[4:] == [(6, 11), (6, 13)]
assert (
    assess(w, [edges.index(tuple(sorted((4 - i, 4 - j)))) for i, j in edges])
    == [(0, 0)] * 6
)

# The second verifier is passed as a path, reads the proposed ordering on stdin.
# Exercise its rejection of incomplete and overlapping covers.
from pathlib import Path
import subprocess, resource, sys, signal


def broken_cover(path):
    rs = Path("cover.csv").read_text().splitlines()
    assert len(rs) == 185
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    for name, subset in [
        ("omission", rs[:-1]),
        ("duplicate representative", rs[:2] + rs[1:-1]),
        ("invalid edge labels", [rs[0], "0,1111111111"] + rs[2:]),
    ]:
        r = subprocess.run(
            [path],
            input="\n".join(subset) + "\n",
            text=True,
            capture_output=True,
            timeout=15,
        )
        assert r.returncode == -signal.SIGABRT and "Assertion" in r.stderr, (
            name,
            r.returncode,
        )
        print("rejected", name)


if __name__ == "__main__":
    broken_cover(sys.argv[1])
