---
title: "Y: the connection family"
description: Y can never be drawn. Sides 1–6 are strongly solved, each a first-player win; play perfect moves against the solver below.
---

Y is a connection game played on a triangular board of side *n*: *n* rows,
*n*(*n*+1)/2 cells. [Jack van Rijswijck's 2006 thesis](https://sites.ualberta.ca/~hayward/theses/jack.pdf)
says it was introduced in the early 1950s by Milnor and Shannon and,
independently, by Schensted (p. 28). Each move places one stone, and you win
by connecting all three sides of the triangle with a single group. A filled
board always has exactly one winner, so Y can never be drawn. Hex reduces to Y.

On every board size the first player wins, by a strategy-stealing argument that
names no moves. The thesis gives the theorem (p. 41) and says that Y is isotone,
meaning an extra stone never hurts (p. 163), but applies the theorem to Hex;
applying it to Y is [this list's own step](/games/connection/y/).

Sides 1 through 6 were strongly solved in 2026 by Brian Liou's game-solver, a
retrograde solve that computes the value of every position. The committed tests
compare the reachable and dense solvers' values for every reachable side-4
position, and the sliced and dense solvers' win/loss totals and start value for
sides 1–5. These solve paths share the same rules code, and the tests do not
establish agreement on every position for side 6.
The explorer below plays perfect moves for sides 3–5, solving each board in your browser.
[Sources and prior art](/games/connection/y/).

## The family, by size

| Side | Cells | Positions | Result |
|-----:|------:|----------:|--------|
| 1 | 1 | 2 | First player wins |
| 2 | 3 | 13 | First player wins |
| 3 | 6 | 257 | First player wins |
| 4 | 10 | 16,505 | First player wins |
| 5 | 15 | 3,337,584 | First player wins |
| 6 | 21 | 2,173,243,128 † | First player wins |

All six sizes are strongly solved.

*† Sides 1–5 count reachable positions; side 6 is the dense-index space
(reachable positions were not separately enumerated). The explorer solves over
the dense index, so its side-5 count (3,492,117) is slightly higher than the
reachable count shown here.*

## Open: side 7

Side 7 (28 cells) is unsolved. Its dense index exceeds 2³² (an estimated
10¹²–10¹³ positions), so a solve needs 64-bit indexing and a value table larger
than RAM. See the [open problem](/games/connection/y/#open-y-side-7).

## Play the solver

Every legal move is coloured by its value under perfect play. Green wins, red
loses. Switch board size with the toggle; each size is solved live in your
browser when you select it.

<iframe src="https://tablebase.brianhliou.com/y.html" title="Y perfect-play explorer" loading="lazy"></iframe>

## More

- [Y data sheet](/games/connection/y/): result, method, citations, and prior art.
