# Submission — Erdős Problem #287 (partial: no dense counterexample with smallest denominator a ≤ 15)

**Claim.** Erdős Problem #287 (open; no prize recorded in sources
checked) asks whether 1 < n_1 < … < n_k, Σ 1/n_i = 1 forces a consecutive
gap ≥ 3. Exhaustive search proves there is **no counterexample with all
gaps ≤ 2 and smallest denominator a ≤ 15**, extending the December 2026
exhaustive dense range a ≤ 12. Finite partial result only; #287 remains
open.

**Method.** For fixed a, aligned pair blocks [a+2j, a+2j+1] each contain a
term, giving largest denominator M ≤ e²(a+1) (integral comparison);
p-adic forcing removes n whose prime-power divisor has a unique multiple
in [a, M]. Depth-first in/out search with gap ≤ 2, long-double sums,
suffix-harmonic pruning, 1e-9 margins (`dense287.c`, `nice -n 10`).
Nodes: a = 13: 444,975,116; a = 14: 2,125,340,833; a = 15:
5,873,687,780. No candidate within 1e-12 of sum 1.

**Verification.** Independent second implementation (chosen-denominator
recursion, no p-adic forcing) agrees at a = 12, closest approach
9.1×10⁻¹², near-misses exact-checked ≠ 1; exact-Fraction brute force
a ≤ 8; planted-target and negative controls pass; clean-copy `./run.sh`
reproduction passed before publication.

**Prior record / December disclosure.** Erdős Problem a Day PARTIAL
submission (~24 Dec 2026): dense search a ≤ 12 (88,222,001 nodes),
bounded-denominator enumeration N ≤ 20. Other Dec 2026 density/sieve
submissions (VERIFIED/PARTIAL) and Chen Zenodo claims
(10.5281/zenodo.25079899; 10.5281/zenodo.25003825) declared in README.
OEIS A192881 (incl. Links) checked 2026-12-26; no dense-search sequence
located. Dated search, not a priority proof; problem open, not untouched.

**Repository.** https://github.com/davidbp87-droid/erdos-287-dense-search-a15
(code, logs, `./run.sh`).

**Authorship / AI disclosure.** Signed David Balsa <davidbp87@gmail.com>.
Publication consent: yes. The work was carried out by an AI agent
(Muse (Meta) Spark 1.3) at David Balsa's direction; he authorised it and
its publication but has not personally checked the mathematics. Not human
peer reviewed.
