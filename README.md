# Three problems in combinatorics

Research notes published by [JustinPP142857](https://github.com/JustinPP142857) on December 1, 2026, with OpenAI Codex assistance. The original questions date from 2010 and 2015.

## Distinguishing binary strings by sliding-window counts

For a length-2n−1 binary string, count ones in every length-n window. Let M(n) be the largest family in which any two strings have a window where one count exceeds twice the other. With H = log₂ n, the proof gives log₂ M(n) = H² + O(H log₂ H). The full argument is a written proof. Two ingredients of the upper bound were separately checked in Lean 4.33.1.

[Proof (PDF)](WindowProfiles-MO215343.pdf) · [LaTeX](WindowProfiles-MO215343.tex) · [Lean lemmas](WindowCrossings.lean) · [Finite checks](verify_windows.py) · [Original question](https://mathoverflow.net/questions/215343)

## A coefficientwise limit for triangular-lattice walk polynomials

Fix d ≥ 0. If k ≥ d and n ≥ max(2d+1, d+3), the coefficients through degree d of the polynomial in MathOverflow 44048 agree exactly with the generating function for ordered pairs of integer partitions. The note also gives the limit for fixed k and treats both readings of the initial condition.

[Proof (PDF)](QSeries-MO44048.pdf) · [LaTeX](QSeries-MO44048.tex) · [Coefficient checks](verify_coefficients.py) · [Original question](https://mathoverflow.net/questions/44048)

## A shortest queen tour of the 7 × 7 board

A queen may move horizontally, vertically or diagonally, with consecutive move lengths differing by exactly one. Every traversed square counts and no square may be revisited. The minimum for all 49 squares is 20 moves, or 21 marked points including the starting square. Two independent exhaustive programs rule out every shorter length.

[Rules, numerical results and reproduction commands](QueenChain-MSE1523038.md) · [Tour diagram (PDF)](TwentyMoveTour.pdf) · [Forward search](forward.cpp) · [Length-sequence search](length_words.cpp) · [Verification output](QueenChain-verification.txt) · [Original question](https://math.stackexchange.com/questions/1523038)

[Download all three notes, sources and verification programs](Research-Solutions-Dec01.zip). These are research notes. Prior references and verification scope appear with each result.
