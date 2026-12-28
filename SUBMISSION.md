Finite partial on Erdos #710 (prize Rs 2,000). Not complete, not
prize-eligible; the asymptotic complete claim (Turturean;
Howe-Huffman-Kohlmeyer-Kruer) is not duplicated.

h(n) = minimum size of a Hall violator at F=f(n)-1. Lemma: the
alternating reachable set Z_L from the unique free left vertex is
contained in every violator, so h(n)=|Z_L| exactly (proof in README).
Exact table n,f(n),h(n) for n<=10000 (f re-verified against OEIS
A390246 b-file; max h=812 at n=9048, agreeing with Boran's largest
returned witness, Hexagon 2611.01097, now proved minimal), plus
checkpoints (20000,42561,1029), (50000,110161,1348),
(100000,226701,2861).

Verification: C matching/DM with assertions for all n; independent
Python Kuhn + brute force n<=22 + 5 negative controls PASS;
clean-copy run.sh PASS; SHA256SUMS included. Novelty checked
2026-12-28 (OEIS incl. b-file/Links direct, Zenodo, DataCite, EPAD,
teorth) as a negative search, documented in README.

Signed David Balsa <davidbp87@gmail.com>, consent yes, Muse (Meta)
Spark 1.3, David authorised/did not personally check, no peer review.
