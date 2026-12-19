"""Verify a pair of different six-point clusters with identical formal spectra."""

import json
from collections import Counter
from itertools import permutations, combinations
from pathlib import Path
from copy import deepcopy
import sys

pairs = list(combinations(range(6), 2))


def require(ok, msg):
    if not ok:
        raise ValueError(msg)


def difference(x, y):
    # Each coordinate encodes 2*(a+b*sqrt(3)).
    a = 0
    b = 0
    for (i, j), (k, ell) in zip(x, y):
        v, w = i - k, j - ell
        a += v * v + 3 * w * w
        b += 2 * v * w
    return (4 * a, 4 * b)


def positive(a, b):
    if a >= 0 and b >= 0:
        return bool(a or b)
    if a <= 0 and b <= 0:
        return False
    return a * a > 3 * b * b if a > 0 else a * a < 3 * b * b


def distances(points):
    D = [[difference(p, q) for q in points] for p in points]
    for i, j in pairs:
        a, b = D[i][j]
        require(positive(a - 4, b), "separation")
    return D


def coefficients(D):
    # Key is the multiset of squared edge lengths selected by a
    # permutation; its size also determines the diagonal variable power.
    c = Counter()
    for p in permutations(range(6)):
        sign = (-1) ** sum(p[i] > p[j] for i, j in pairs)
        key = tuple(sorted(D[i][j] for i, j in enumerate(p) if i != j))
        c[key] += sign * (-1) ** len(key)
    return {key: x for key, x in c.items() if x}


def check(data):
    require(type(data) is dict and set(data) == {"triangle", "tips", "apex"}, "fields")
    for k, n in (("triangle", 3), ("tips", 2), ("apex", 2)):
        a = data[k]
        require(type(a) is list and len(a) == n, "size")
        for p in a:
            require(type(p) is list and len(p) == 3, "point")
            for v in p:
                require(
                    type(v) is list
                    and len(v) == 2
                    and all(type(e) is int and abs(e) <= 10000 for e in v),
                    "coordinate",
                )
    A, B = [distances(data["triangle"] + data["tips"] + [ap]) for ap in data["apex"]]
    require(
        sorted(A[i][j] for i, j in pairs) == sorted(B[i][j] for i, j in pairs),
        "distance multiset",
    )
    for pi in permutations(range(6)):
        require(any(A[i][j] != B[pi[i]][pi[j]] for i, j in pairs), "congruent")
    c = coefficients(A)
    require(c == coefficients(B), "formal spectrum")
    return len(set(A[i][j] for i, j in pairs)), len(c)


def tests(data):
    trials = []
    for keys, v in [
        (["apex", 1], data["apex"][0]),
        (["apex", 0, 2, 0], 7),
        (["tips", 0, 1, 0], False),
        (["triangle", 1], data["triangle"][0]),
        (["tips", 1, 0, 1], 2),
        (["tips", 0, 2, 0], 1),
        (["tips", 1, 0, 0], 1),
        (["triangle", 2, 0, 0], -2),
    ]:
        bad = deepcopy(data)
        obj = bad
        for k in keys[:-1]:
            obj = obj[k]
        obj[keys[-1]] = v
        trials.append(bad)
    for i, bad in enumerate(trials):
        try:
            check(bad)
        except ValueError as e:
            print("reject", i + 1, e)
        else:
            raise ArithmeticError("mutation unexpectedly passed")


if __name__ == "__main__":
    data = json.loads(
        Path(sys.argv[1] if len(sys.argv) > 1 else "six.json").read_text()
    )
    s, t = check(data)
    print(
        "noncongruent: 720 permutations excluded,",
        s,
        "lengths,",
        t,
        "nonzero determinant terms",
    )
    if len(sys.argv) == 1:
        tests(data)
