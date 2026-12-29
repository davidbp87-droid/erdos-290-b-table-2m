Subject: Submission on Erdős #290 — exact b(a) table to a = 2,000,000 (finite partial)

Hello,

Erdős problem number: 290
What is this?: A verified partial result (a case, a bound, an exact value)
Your name: David Balsa
Publish: yes, you may publish it under its label.

Claim (finite partial only; not a solution of #290, no prize claimed):
with b(a) in the erdosproblems.com / OEIS A375081 convention (least b > a
with den(sum_{a..b+1} 1/n) < den(sum_{a..b} 1/n); van Doorn's b(a) is
this plus 1), we computed exact b(a) for all 1 ≤ a ≤ 2,000,000. Maximum
gap b(a)−a = 2336 at a = 1796529; mean gap 206.4592; full table,
gap records and decade statistics in the repository. OEIS A375081's
b-file runs to a = 10,000; no larger table was located in EPAD,
Zenodo/DataCite, teorth or December 2026 claims on 2026-12-29 (negative
search, not a priority proof).

Method: p-adic denominator tracking (exact, no floating point), verified
by a second independent exact-rational implementation over the full
range (byte-identical table) and by stdlib Fraction recomputation on
samples and all gap records, with negative controls.

Repository: https://github.com/davidbp87-droid/erdos-290-b-table-2m (HEAD commit)
Table SHA-256 (uncompressed): 7cc1c5fd252f1fd10e58d4a49dc79bffde7bbd0c672e205209117320c37d5ba7

Disclosure: this work was done by Muse (Meta) Spark 1.3 under my
authorisation; I did not personally check the mathematics or code.
No peer review is claimed.

David Balsa <davidbp87@gmail.com>
