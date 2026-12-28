# Erdős #710 — minimal Hall violator size h(n), exact table n ≤ 10000

Finite partial result on Erdős Problem #710 (prize ₹2,000): **not** a
complete solution and not prize-eligible. The asymptotic
f(n) ~ (√2/e)·n·√(log n) was announced by Turturean and formalised by
Howe–Huffman–Kohlmeyer–Kruer (Hexagon 2611.00754, Nov 2026); that
complete claim is theirs and is not duplicated here.

## Definitions

f(n) = least F such that the open interval (n, n+F) contains distinct
integers a_1,…,a_n with k | a_k for 1 ≤ k ≤ n (OEIS A390246).

At F−1 no such system exists, so by Hall's theorem some set
S ⊆ {1,…,n} has fewer neighbours (multiples in (n, n+F−1)) than |S|.
Boran (Hexagon 2611.01097, 26 Nov 2026) observed every such violator
has deficiency exactly one: |N(S)| = |S| − 1 (deleting the single
candidate n+F−1 from the feasible threshold). He computed matchings
for n ≤ 10000 and reported the largest witness his procedure returned
(812 elements at n = 9048), but no table of witness sizes and no
minimality statement.

Define **h(n) = minimum |S| over Hall violators S at F = f(n)−1**.

## Lemma (minimality of the alternating reachable set)

Let M be a maximum matching at F−1 (size n−1, one free left vertex
u0) and Z_L the set of left vertices reachable from u0 by alternating
paths (non-M edges left→right, M edges right→left), Z_R the reachable
right vertices. Then Z_L is a Hall violator with N(Z_L) = Z_R and
|Z_L| = |Z_R| + 1, and **Z_L ⊆ S for every Hall violator S**; hence
h(n) = |Z_L|, and Z_L is the unique inclusion-minimal violator.

Proof. N(Z_L) = Z_R by construction (every neighbour of a reachable
left vertex is reached), and M matches Z_R bijectively onto
Z_L ∖ {u0}, so |Z_L| = |Z_R| + 1. Let S be any violator, so
|N(S)| = |S| − 1. M matches at most |N(S)| vertices of S (their
partners lie in N(S)); since M leaves exactly one left vertex
unmatched, u0 ∈ S and M matches N(S) bijectively onto S ∖ {u0}, with
no vertex of N(S) matched outside S. Induction along alternating
paths from u0 then gives Z_L ⊆ S and Z_R ⊆ N(S). ∎

## Results (exact, computer-verified)

- `table10000.txt`: n, f(n), h(n) for **1 ≤ n ≤ 10000**. The f(n)
  column agrees with OEIS A390246's b-file (included as
  `b390246.txt`, read directly 2026-12-28) and is independently
  re-verified here: a covering matching at F and a Hall violator at
  F−1 for every n.
- h(1..20) = 1,1,1,3,1,4,5,3,8,5,10,4,4,9,13,7,7,9,9,5.
- max h(n) for n ≤ 10000 is **812 at n = 9048** (agreeing with the
  largest witness Boran's procedure returned; by the Lemma it is the
  exact minimum there, and no smaller violator exists at any n ≤ 10000
  beyond the tabulated h(n)). Mean h ≈ 418.80 over n ≤ 10000;
  h(n) = 1 only for n ∈ {1,2,3,5}.
- Checkpoints (`checkpoints.txt`), f by binary search + matching,
  h by the Lemma: (n, f, h) = (20000, 42561, 1029),
  (50000, 110161, 1348), (100000, 226701, 2861). The f values at
  50000/100000 agree with Boran's.

## Verification

- `compute.c` (C, greedy + BFS augmenting paths, `nice -n 10`):
  regenerates the table from the OEIS b-file and the checkpoints
  (`./compute single N`); asserts matching sizes, one free vertex,
  N(Z_L) = Z_R, |Z_L| = |Z_R| + 1 for every n.
- `verify.py` (independent Python, Kuhn matching): brute-force
  minimal violator and exact f for n ≤ 22; Kuhn+DM recomputation for
  n ≤ 300 and n ∈ {500, 1000, 2000}; 5 negative controls (perturbed
  F/h) all rejected. `ALL CHECKS PASS`.
- Clean-copy `run.sh` reruns a table prefix and the verifier.

## Novelty check (2026-12-28, before computing and before publishing)

Negative search, not a priority proof: OEIS A390246 page/b-file/Links
read directly (f to n = 10000, no h); OEIS term search for h(1..20)
no results; Zenodo records on #710 concern truncated denominators
(24703633 etc.), no h table; DataCite query "Erdos 710 Hall witness"
0 records; Erdős Problem a Day: no #710 submission with witness sizes
(Boran's Hexagon note is the closest, cited above); teorth/erdosproblems
issues: no relevant claim (PR #464 only links OEIS). A Dec-2026 blog
claims exact f(n) to 10^8 unpublished; we claim no f values beyond
re-verification and Boran's checkpoints.

## Authorship / disclosure

Signed: David Balsa <davidbp87@gmail.com>. Publication consent: yes.
Produced with Muse (Meta) Spark 1.3. David authorised this work and
publication and did not personally check the mathematics.
No peer review.
