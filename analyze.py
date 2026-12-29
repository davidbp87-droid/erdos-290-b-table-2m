#!/usr/bin/env python3
"""Write results.json from b_table.txt (statistics only; see verify.py)."""
import json
import os

from verify import load_table, stats

rows, sha = load_table()
st = stats(rows)
st["sha256_b_table"] = sha
st["convention"] = ("b(a) least b>a with den(sum_{a..b+1} 1/n) < "
                    "den(sum_{a..b} 1/n); OEIS A375081 convention; "
                    "van Doorn's b(a) equals this plus 1")
with open(os.path.join(os.path.dirname(os.path.abspath(__file__)),
                       "results.json"), "w") as f:
    json.dump(st, f, indent=1)
print(json.dumps({k: st[k] for k in
                  ("A", "max_gap", "max_gap_at", "mean_gap", "median_gap",
                   "min_ratio_a_ge_1000", "sha256_b_table")}, indent=1))
print("gap records:", st["gap_records"])
print("low ratio records (last 5):", st["low_ratio_records_a_ge_1000"][-5:])
