# Erdős problem #290 — exact b(a) table for a ≤ 2,000,000

**Outcome class: finite partial result only.** This package does not solve
Erdős problem #290, is not a complete solution, and is not prize-eligible
(#290 carries no Erdős prize in the teorth community database, checked
2026-12-29). The existence question was already resolved affirmatively by
van Doorn (arXiv:2411.03073); what remains open is the growth of b(a).
This package extends the exact table of b(a) and reports gap statistics.

## Statement and convention

For a ≥ 1, let b(a) be the least b > a such that, writing the sums in
lowest terms,

  den( sum_{n=a}^{b+1} 1/n ) < den( sum_{n=a}^{b} 1/n ).

This is the erdosproblems.com / OEIS A375081 convention (example: b(3) = 5,
since 1/3+1/4+1/5 = 47/60 and adding 1/6 gives 19/20). **Warning:**
van Doorn's paper defines b(a) as the drop endpoint itself, i.e. his
b(a) equals the b(a) here plus 1; his bounds
a + 0.54 log a < b(a) ≤ 4.374(a−1) (large a) and the liminf constant
≈ 0.546 for (b(a)−a)/log a refer to his convention, so in the convention
here the gap b(a)−a is one less.

## Result

Exact b(a) for every 1 ≤ a ≤ 2,000,000 (`b_table.txt.gz`, SHA-256 of the
uncompressed table in `results.json`). Headline statistics (full data in
`results.json`):

- maximum gap b(a)−a = 2336, attained at a = 1796529;
- mean gap 206.4592, median gap 169;
- gap records and decade means in `results.json`;
- smallest (b(a)−a+1)/log a for a ≥ 1000 (van Doorn gap ratio) =
  0.694981 (at a=420831), consistent with the known liminf ≈ 0.546… (a finite minimum
  over a bounded range, not a bound on the liminf).

Novelty check (2026-12-29, before computing and repeated before
publishing): OEIS A375081 b-file runs to a = 10,000 (read 2025-12-25 by
this team; OEIS page/terms re-checked by search 2026-12-29); no larger
b(a) table was located in EPAD submissions, Zenodo/DataCite, the teorth
database, or December 2026 claims (negative search, not a priority
proof). December 2026 work on #290 located was a Lean formalisation of
van Doorn's existence proof, not a table. This team's own unpublished
December 2025 computation reached a ≤ 200,000 and was never published;
this package recomputes from scratch and extends it tenfold.

## Method

Primary (`padic290.cpp`, adapted from the team's unpublished Dec 2025
checker): for each a, track v_p(S_b) and the unit part of
S_b = sum_{n=a}^{b} 1/n modulo p^prec for primes p dividing some term
denominator. Adding 1/(b+1) changes the reduced denominator's p-part
only for p | (b+1), so the exact ratio den(S_{b+1})/den(S_b) is a product
over p | (b+1); the drop test is ratio < 1. If a cancellation exceeds
the tracked precision, the exact p-adic state is recomputed from the
interval (fallback counter in `compute.log`); the program stops rather
than guessing if even that is unresolved. No floating point.

Second implementation (`rat290.cpp`, independent): exact rational
arithmetic with a hand-written base-10^9 bigint, incrementally adding
1/b and reducing by the exact gcd factor
g = d·gcd(u·(b/d)+v/d, d) where d = gcd(v, b), S = u/v; drop iff g > b.
Run over the full range by `verify_full.sh`; outputs compared byte for
byte.

Third check (`verify.py`, Python stdlib): exact `fractions.Fraction`
recomputation for a ≤ 2000, every gap-record a, and a deterministic
sample; negative controls (b±1 rejected, convention pinned at b(3)=5);
statistics recomputed and compared with `results.json`.

## Reproduce

    ./run.sh 2000000        # primary, resumable 100k chunks, nice -n 10
    ./verify_full.sh        # second implementation, full range, cmp
    python3 analyze.py      # results.json from b_table.txt
    python3 verify.py       # stdlib checks (uses b_table.txt or .gz)

## Disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
This work was done by Muse (Meta) Spark 1.3 under David's authorisation;
David did not personally check the mathematics or the code. No peer
review is claimed.
