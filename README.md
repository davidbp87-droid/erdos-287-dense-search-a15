# Erdős Problem #287 — no dense Egyptian counterexample with smallest denominator a ≤ 15

**Outcome class: finite partial result.** Erdős Problem #287 (open): if
1 < n_1 < … < n_k and Σ 1/n_i = 1, must some consecutive gap
n_{i+1} − n_i be at least 3? The example 1 = 1/2 + 1/3 + 1/6 shows 3
would be best possible. A counterexample is a set with all gaps ≤ 2
("dense"). This package proves by exhaustive search:

**There is no dense set with reciprocal sum exactly 1 and smallest
denominator a ≤ 15.** (Extending the December 2026 exhaustive range
a ≤ 12; see prior record below.)

This does not solve #287 and bounds no hypothetical counterexample's
smallest denominator beyond 15.

## Method

Fix the smallest denominator a. Two bounds make the search finite and
pruned:

1. **Height bound M ≤ e²(a+1).** The aligned pair blocks
   [a+2j, a+2j+1] each contain a term of any dense set starting at a
   (an empty block forces a gap ≥ 3). If there are J blocks up to the
   largest term, 1 = Σ 1/n_i ≥ Σ_{j<J} 1/(a+2j+1)
   ≥ (1/2) ln((a+2J+1)/(a+1)) by integral comparison, so
   M ≤ a+2J+1 ≤ e²(a+1). We search to M = ⌈e²(a+1)⌉ (conservative).
2. **p-adic forcing.** If a prime power q | n has a unique multiple in
   [a, M], then n cannot belong to an integer-sum set (the p-part of the
   denominator cannot cancel), so n is forced out.

`dense287.c` depth-first searches in/out decisions for n = a..M with
gap ≤ 2 enforced, long-double reciprocal sums, suffix-harmonic pruning,
and margins 1e-9 (far above accumulated rounding error < 1e-15; any leaf
within 1e-12 of 1 would be printed as a CANDIDATE for exact checking —
none occurred). Node counts (`logs/dense287_a2_15.txt`): a = 12:
92,777,273; a = 13: 444,975,116; a = 14: 2,125,340,833;
a = 15: 5,873,687,780. No candidate at any a ≤ 15.
All runs under `nice -n 10`.

## Verification

- Second implementation `alt_dense287.c` (recursion over chosen
  denominators, gaps 1/2, no p-adic forcing, different pruning) agrees:
  no candidate for a = 12 (287,110,943 nodes; closest approach
  9.1×10⁻¹², and the 10 near-miss sets within 1e-9 were checked exactly
  with rational arithmetic — none sums to 1).
- `verify.py`: exact-Fraction brute force for a ≤ 8 (no solutions);
  planted-target control (a dense set with known sum is found by the
  same generator); negative control {2,3,6} correctly excluded (gap 3);
  pair-block integral bound checked numerically.
- `./run.sh` reproduces a ≤ 12 plus the verifier; `FULL=1 ./run.sh`
  reruns a = 13..15 and the alt implementation at a = 12. Clean-copy
  reproduction was performed before publication (see SUBMISSION.md).

## Prior record and novelty caveat (searches dated 2026-12-26)

- Erdős Problem a Day submission reviewed ~24 December 2026 (PARTIAL):
  exhaustive enumeration with bounded max denominator (N = 20: 21
  solutions; N = 12: 2), dense/gap-≤2 search for smallest denominator
  a ≤ 12 (88,222,001 nodes, no counterexample), minimum max-gap 3
  attained only by {2,3,6} in completed ranges; pair-density bound
  M < e²n_1 and the p-adic lemma are also proved there. Our a = 13..15
  extends that dense range; the height bound above is our own derivation
  of the same shape.
- Other December 2026 work (declared, not used): Erdős Problem a Day
  submissions on density/sieve bounds for exceptional gap patterns
  (VERIFIED 21–22 Dec and PARTIAL, Ecam70 and others; common-start sieve
  at width 2000, VERIFIED); Zenodo/aiXiv claims by Wankang Chen
  (10.5281/zenodo.25079899, 11 Dec 2026; effective triple-exponential
  threshold, 10.5281/zenodo.25003825, 9 Dec 2026). These concern density
  and large denominators, not the exact small-a range.
- OEIS checked before computing: A192881 (shortest Egyptian
  representation of 1 starting with 1/n; Links incl. decompositions file,
  updated Dec 2026) is related but does not tabulate dense counterexamples;
  no OEIS sequence for the dense search was located. Zenodo/DataCite and
  Erdős Problem a Day submissions checked as above. Dated search, not a
  priority proof; #287 is open and heavily worked in December 2026, not
  untouched.

## Authorship / AI disclosure

Signed David Balsa <davidbp87@gmail.com>. Publication consent: yes.
The work was carried out by an AI agent (Muse (Meta) Spark 1.3) at David
Balsa's direction; he authorised it and its publication but has not
personally checked the mathematics. Not human peer reviewed.
