<!-- GENERATED from data/games/y.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Y (side 6)

[Connection games](../families/connection.md) · [all families](../README.md#families) · [data](../data/games/y.yaml)

*Also known as: Game of Y, Y-game.*

First player wins. Strongly solved for board sides 1-6 — the game-theoretic value of every position is known — and the first player wins from the start at each of these sizes. For larger sides, that the first player wins is this list's own step from a published theorem (see the notes). Y can never draw (the Y theorem), confirmed: every position is a win or a loss.

| | |
|---|---|
| Result | First player wins |
| Strength | Strong |
| Method | Retrograde analysis, Brute-force enumeration |
| Year | 2026 |
| Solved by | Brian Liou (open-source game-solver engine, 2026), sides 1-6; see the prior-art note. |
| Source | [Liou 2026](https://github.com/brianhliou/game-solver/blob/447f644826998390e3fd9b494e5944a6bdc5e64f/README.md)\* |
| Board | Triangular board of hexagonal cells; side n has n rows and n(n+1)/2 cells (side 6 = 21 cells). Players alternately place a stone of their colour on an empty cell; a player wins by connecting all three sides of the triangle with one group. Hex reduces to Y. Strongly solved here for sides 1-6. |
| Evidence | self-archived\* |

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2006 | all sizes | first player wins (strategy stealing, names no moves) | Ultra-weak | this list's own step, applying to Y a theorem in Jack van Rijswijck's thesis; the argument is older | [source](https://sites.ualberta.ca/~hayward/theses/jack.pdf) |
| 2026-06-19 | sides 1-6 | first player wins at every size; no position is a draw | Strong | Brian Liou | [source](https://github.com/brianhliou/game-solver) |

_Superseded rows stay in the table._

<a id="open-y-side-7"></a>

## Open problem: Y (side 7)

| | |
|---|---|
| Status | Smaller board solved |
| Solved so far | Sides 1-6 strongly solved; first player wins at every size |
| Next target | Side 7 (28 cells), slice by slice |
| Barrier | memory, storage: The solver works through the board one stone count at a time and holds two such slices in memory. Side 6 has 2,173,243,128 count-legal positions and needs about 800 MB that way. The same count for side 7 is 4,142,457,992,363 positions, about 1,900 times as many, and its two largest neighbouring slices would take about 1.3 TB at one byte a position. Side 7 therefore needs 64-bit indexing and slices kept on disk. |
| Latest result | [Liou 2026](https://github.com/brianhliou/game-solver) (2026-06-19)\* |
| Last checked | 2026-12-28 |
| Record | [data/open/y-side-7.yaml](../data/open/y-side-7.yaml) |

Searches for newer work:

- **2026-12-28** · Looked for: a solution of Y on side 7 or larger, by web search and on the GamesCrafters page for Y. Result: none; the GamesCrafters page offers any side length but gives no winners.

## References

- [Brian Liou, game-solver results (2026): side-6 first-player win, solved by slice-by-slice retrograde analysis](https://github.com/brianhliou/game-solver/blob/447f644826998390e3fd9b494e5944a6bdc5e64f/README.md)
- [Committed Y tests: reachable counts for sides 1–5, reachable/dense value agreement on side 4, and sliced/dense aggregate agreement on sides 1–5](https://github.com/brianhliou/game-solver/blob/891f85ef94d3e58f2784d5d16c4cc680f3d3a748/engine/tests/y.rs)
- [Committed Y implementation: count-legal indexing and sequential slice-by-slice solver](https://github.com/brianhliou/game-solver/blob/891f85ef94d3e58f2784d5d16c4cc680f3d3a748/engine/src/games/y.rs)
- [Side-6 solver commit (2026-06-19): estimated memory requirement of about 800 MB](https://github.com/brianhliou/game-solver/commit/891f85ef94d3e58f2784d5d16c4cc680f3d3a748)
- [GamesCrafters (UC Berkeley), GamesmanClassic mgameofy.c (Andrew Esteban, 2023): Y solver code supporting board dimensions 4–7](https://github.com/GamesCrafters/GamesmanClassic/blob/master/src/mgameofy.c)
- [Jack van Rijswijck, "Set Colouring Games", PhD thesis, University of Alberta, 2006: who introduced Y, and a full Y board has exactly one winner (p. 28); Y is isotone, meaning an extra stone never hurts (p. 163); and an isotone game with a colour-swapping symmetry is a first-player win from any position the symmetry leaves unchanged (p. 41, corollary to Theorem 5.6.2, which the thesis applies to Hex)](https://sites.ualberta.ca/~hayward/theses/jack.pdf)
- [Kadon Enterprises, seller of a Y board: names Charles Titus and Craige Schensted as the inventors of Y and dates the original edition of their book Mudcrack Y & Poly-Y to 1975 (the book itself was not read)](https://www.gamepuzzles.com/abstract.htm)

## Resources

**Code**

- [game-solver — generic retrograde engine (the game-solver repository); Y is a plugin (engine/src/games/y.rs), solved and tested in CI.](https://github.com/brianhliou/game-solver)

**Explorers**

- [Y explorer, sides 3–5: every move labelled win or loss](https://solvedgames.brianhliou.com/families/y/)

## Notes

Y is a connection game on a triangular grid. Players place stones in turn, and
a player wins by joining all three sides with one connected group. Y
generalizes Hex (Hex reduces to Y), and like Hex it cannot be drawn: by the Y
theorem a full board always has exactly one player connecting all three sides,
and both players can never connect at once.

On every board size the first player wins, by a Hex-style strategy-stealing
argument that names no moves (an ultra-weak result). Jack van Rijswijck's 2006
thesis gives the theorem (p. 41) and says that Y is isotone, meaning an extra
stone never hurts (p. 163), but applies the theorem to Hex. Applying it to Y is
this list's own step: both players have the same goal, so swapping the colours
is a symmetry, and it leaves the empty board unchanged.

This page used to credit that result to Craige Schensted and Charles Titus's
1975 book "Mudcrack Y and Poly-Y", linking Wikipedia. The book was not read and
the Wikipedia page does not state the result. On the game's origin, the thesis
says Y was introduced in the early 1950s by Milnor and Shannon and,
independently, by Schensted (p. 28).

For sides 1-6 the game-solver engine computed the value of every position by
retrograde analysis. The first player wins from the start at every size and no
position is a draw; both are checked as correctness invariants, since a wrong
board model would turn up a draw. The position counts are side 1 (2
positions), side 2 (13), side 3 (257), side 4 (16,505), side 5 (3,337,584
reachable) and side 6 (2,173,243,128 count-legal index).

The two measures differ. Sides 1-5 count reachable positions, found by forward
discovery. Side 6 counts the tight count-legal index, a superset that also
includes positions that are count-legal but unreachable, because side 6 was
solved by the dense slice solver; the figures are not directly comparable. At
every size the solver classifies positions as wins or losses. The sliced
solver has no draw branch and asserts that a nonterminal position has a move.

The committed tests compare reachable and dense values for every reachable
side-4 position. They compare sliced and dense win/loss totals and the start
value for sides 1–5. These solve paths share the Y rules implementation;
the tests do not establish every-position agreement on side 6. The side-6
solver is sequential, with an estimated memory requirement of about 800 MB
in its introducing commit.

The earlier solver found is GamesCrafters' GamesmanClassic `mgameofy.c` (A.
Esteban, 2023), which has Y code for dims 4-7. It publishes no game values,
has no accompanying paper, and declares draws possible (`kTieIsPossible =
TRUE`) for a game that cannot draw. Configurable dimensions alone do not
establish completed solves. The search was not exhaustive and no priority
is claimed; this entry records the sides solved (1-6), with credit to the
earlier GamesCrafters work.

Side 7 (28 cells) has a count-legal index beyond 2^32, and is the natural next
target using external-memory (disk-paged) slices.
