# Erdős #790 — exact maximum in the box [-20, 20] is 25

**Result (finite partial result; the problem itself is not solved).**
Let a set `B` of integers be *sum-free* (in the sense of Erdős problem
#790) if no element of `B` is the sum of two or more distinct other
elements of `B`. Let `g(A)` be the largest size of a sum-free subset of
`A`, and `l(n)` the largest `k` such that every `n`-element set of
integers contains a sum-free `k`-subset.

We prove:

> **The largest subset `A` of `[-20, 20]` with `g(A) <= 6` has exactly
> 25 elements.** Equivalently, there is no 26-element subset of
> `[-20, 20]` without a sum-free 7-subset, and 25 is attained.

This extends the previously published box evidence: Bitmatico
(EPAD submission c6ejcc, VERIFIED 2026-12-22; Zenodo 25527973) proved
`l(n) = 6` for `17 <= n <= 25`, with a 25-element witness `g(A) = 6`,
and reported no 26-element example inside `[-17, 17]`. Whether a
26-element set of integers (unbounded) with `g(A) <= 6` exists — i.e.
whether `l(26) = 6` or `7`, equivalently whether `M(6) = 25` — remains
open. Nothing here bears on the asymptotic questions of #790, and no
prize attaches to #790.

## Proof

A set `A` has `g(A) <= 6` iff it contains none of the sum-free
7-subsets of the box. There are exactly **38,624** sum-free 7-subsets
of `[-20, 20]` (`clauses_box20.json`). So the claim is: no 26-subset
of the 41-element box contains none of these 38,624 forbidden sets,
while the 25-element witness in `witness.json` (Bitmatico's set)
contains none of them.

Two independent implementations establish this:

1. `verify2.c` (C, no dependencies): enumerates the sum-free
   7-subsets of the box directly from the literal definition, then a
   DPLL search (unit propagation: 6 chosen elements of a forbidden
   set force the 7th out; cardinality bounds for the target size 26)
   proves UNSAT. Output: `box [-20,20] sum-free 7-subsets (clauses) =
   38624`, `target 26: UNSAT (dpll nodes 1760027)`, about 4.5 minutes
   on one core. It also proves the smaller boxes `[-17,17]` (4.6 s,
   68,253 nodes; reproducing the earlier evidence) and `[-19,19]`
   (56 s, 634,815 nodes) as controls.
2. `verify.py` (Python): checks from the literal definition that all
   38,624 listed clauses are sum-free 7-subsets of the box, that the
   witness has no sum-free 7-subset but does have sum-free 6-subsets
   (so `g(witness) = 6`), and the negative control that adding any
   further box element to the witness creates a sum-free 7-subset.
   A MILP (SciPy/HiGHS) over the same clauses independently returned
   optimum 25 for the boxes `[-16,18]`, `[-18,18]` and `[-19,19]`
   (for `[-20,20]` HiGHS did not close the gap in 240 s; the DPLL
   proof above is the certificate for that box).

Heuristic search for an unbounded 26-witness (CEGAR/MILP, hill
climbing and annealing over `[-32,32]`, all `nice -n 10`) found no
example; the best 26-sets found still contained 3 sum-free 7-subsets,
e.g. `{-15,-13,-11,-10,-9,-8,-7,-6,-5,-4,-3,-2,-1,1,2,3,4,5,6,7,8,9,12,14,17,18}`.
This is evidence only, not a proof that `M(6) = 25`.

## Reproduce

```sh
bash run_tests.sh
```

compiles `verify2.c`, runs the DPLL proof for `[-20,20]` target 26
(and the `[-17,17]` control), and runs `verify.py`.

## Authorship and disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
The work was produced by Muse (Meta), model Spark 1.3, under David's
standing authorisation for this research programme; David authorised
the work and did not personally check the mathematics. Not peer
reviewed. The 25-element witness is Bitmatico's (cited above), not
ours.
