#!/usr/bin/env python3
"""Independent verification of the #290 b(a) table (stdlib only).

Convention (erdosproblems.com / OEIS A375081): b(a) is the least b > a such
that den(sum_{n=a}^{b+1} 1/n) < den(sum_{n=a}^{b} 1/n), denominators in
lowest terms.  Note van Doorn's b(a) is this b(a)+1 (the drop endpoint).

Checks:
 1. table integrity: a = 1..A consecutive, b > a everywhere;
 2. exact recomputation with fractions.Fraction for all a <= 2000, every
    gap-record a, and a deterministic pseudo-random sample of 200 a values;
 3. negative controls: b+1 and b-1 must fail the exact test on samples,
    and the shifted (van Doorn) convention must not match the table;
 4. statistics recomputed from the table and compared with results.json.
"""
import gzip
import hashlib
import json
import math
import os
import random
import sys
from fractions import Fraction

HERE = os.path.dirname(os.path.abspath(__file__))


def load_table():
    plain = os.path.join(HERE, "b_table.txt")
    gz = plain + ".gz"
    if os.path.exists(plain):
        data = open(plain, "rb").read()
    else:
        data = gzip.open(gz, "rb").read()
    rows = []
    for line in data.decode().splitlines():
        a, b = line.split()
        rows.append((int(a), int(b)))
    return rows, hashlib.sha256(data).hexdigest()


def exact_b(a):
    """Least b > a with den(S_{b+1}) < den(S_b), exact rational arithmetic."""
    s = Fraction(1, a)
    b = a
    while True:
        s2 = s + Fraction(1, b + 1)
        if b > a and s2.denominator < s.denominator:
            return b
        s, b = s2, b + 1


def stats(rows):
    A = rows[-1][0]
    records = []
    best = -1
    for a, b in rows:
        if b - a > best:
            best = b - a
            records.append([a, b, b - a])
    decades = []
    lo = 1
    while lo <= A:
        hi = min(A, lo * 10 - 1) if lo > 1 else 9
        seg = [b - a for a, b in rows if lo <= a <= hi]
        if seg:
            decades.append({
                "a_range": [lo, hi],
                "mean_gap": sum(seg) / len(seg),
                "max_gap": max(seg),
            })
        lo = hi + 1
    # smallest (gap+1)/log a for a >= 1000 (van Doorn gap = OEIS gap + 1);
    # descriptive float statistic, records by strict improvement
    low_records = []
    best_ratio = float("inf")
    for a, b in rows:
        if a < 1000:
            continue
        r = (b - a + 1) / math.log(a)
        if r < best_ratio:
            best_ratio = r
            low_records.append([a, b, r])
    gaps = sorted(b - a for a, b in rows)
    return {
        "A": A,
        "max_gap": best,
        "max_gap_at": [a for a, b in rows if b - a == best],
        "gap_records": records,
        "mean_gap": sum(gaps) / len(gaps),
        "median_gap": gaps[len(gaps) // 2],
        "decades": decades,
        "low_ratio_records_a_ge_1000": low_records,
        "min_ratio_a_ge_1000": best_ratio,
    }


def main():
    rows, sha = load_table()
    A = len(rows)
    assert [a for a, _ in rows] == list(range(1, A + 1)), "a not consecutive"
    assert all(b > a for a, b in rows), "b <= a somewhere"
    table = dict(rows)
    st = stats(rows)
    print(f"table A={A} sha256={sha}")
    print(f"max gap {st['max_gap']} at a={st['max_gap_at']}, "
          f"mean gap {st['mean_gap']:.4f}, median {st['median_gap']}")

    check_a = set(range(1, 2001))
    check_a.update(a for a, _, _ in st["gap_records"])
    rng = random.Random(290)
    check_a.update(rng.randrange(1, A + 1) for _ in range(200))
    check_a.update([A - 2, A - 1, A])
    for a in sorted(check_a):
        got = exact_b(a)
        assert got == table[a], f"a={a}: exact {got} != table {table[a]}"
    print(f"exact Fraction recomputation: {len(check_a)} values OK")

    # negative controls
    assert table[3] == 5, "convention: b(3)=5 (OEIS), not 6 (van Doorn)"
    sample = [a for a in sorted(check_a) if a > 10][:50]
    for a in sample:
        assert exact_b(a) != table[a] + 1
        assert exact_b(a) != table[a] - 1
    print("negative controls OK (b+-1 rejected, convention pinned)")

    rj = os.path.join(HERE, "results.json")
    if os.path.exists(rj):
        saved = json.load(open(rj))
        assert saved["A"] == A and saved["sha256_b_table"] == sha
        assert saved["max_gap"] == st["max_gap"]
        assert saved["gap_records"] == st["gap_records"]
        print("results.json consistent")
    print("VERIFY PASS")
    return st, sha


if __name__ == "__main__":
    main()
