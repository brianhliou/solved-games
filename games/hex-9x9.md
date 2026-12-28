<!-- GENERATED from data/games/hex-9x9.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Hex (9×9, all openings)

[Connection games](../families/connection.md) · [all families](../README.md#families) · [data](../data/games/hex-9x9.yaml)

*Also known as: Nash, John, Con-Tac-Tix, Polygon.*

First player (Black) wins with perfect play. All 81 opening moves on the 9×9 board are now resolved: the most-central openings win for the first player, while losing openings lie mostly along the first player's own edges and include the acute corners — so the first player wins simply by opening on a central cell.

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Depth-first PNS, Proof-number search, Strategy-stealing |
| Year | 2012 |
| Solved by | Jakub Pawlewicz & Ryan B. Hayward (building on Henderson, Arneson & Hayward for 8×8 and Yang, Liao & Pawlak / Hayward et al. for 7×7) |
| Source | [Pawlewicz et al. 2012](https://webdocs.cs.ualberta.ca/~hayward/papers/pawlhayw.pdf) |
| Board | 9×9 rhombus of hexagonal cells (81 cells); two opposite sides per player, first player connects their pair; no-swap (no pie rule) ruleset |
| Distance to result | The hardest 9×9 opening (a6) required about 111 days of cumulative computation using 24 threads on 12 physical Xeon cores. The paper gives a principal variation for a6; no single uniform ply count is given. |
| Evidence | refereed |

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 1969 | larger boards, 10×10 included: openings at the acute corner and at the cell beside it on the first player's own edge | first player loses; the proof names no winning reply | — | Anatole Beck, as reported by Jack van Rijswijck (2006) | [source](https://sites.ualberta.ca/~hayward/theses/jack.pdf) |
| 2000 | larger boards, 10×10 included: opening at the cell beside the acute corner, on the first player's own edge | first player loses; sources differ on the date: this paper cites Beck 2000, the thesis in the 1969 row says 1969 | — | Anatole Beck, as reported by Hayward et al. in the 7×7 paper (p. 273) | [source](https://sites.ualberta.ca/~hayward/papers/solving7x7hex.pdf) |
| 2003 | 7×7, all openings | winner found for each of the 49 openings; the first player wins the board | Weak | Hayward, Björnsson, Johanson, Kan, Po & van Rijswijck | [source](https://webdocs.cs.ualberta.ca/~hayward/papers/solving7x7hex.pdf) |
| 2009 | 8×8, all openings | winner found for each opening; the first player wins the board | Weak | Philip Henderson, Broderick Arneson & Ryan B. Hayward | [source](https://webdocs.cs.ualberta.ca/~hayward/papers/solve8.pdf) |
| 2012-04 | 9×9, all openings | winner found for each opening; the first player wins the board | Weak | Jakub Pawlewicz & Ryan B. Hayward | [source](https://sites.ualberta.ca/~hayward/hex/) |
| 2013-03 | 10×10, opening f5 | Black (first player) wins with f5; open entry hex-10x10 tracks the rest | — | Jakub Pawlewicz & Ryan B. Hayward | [source](https://webdocs.cs.ualberta.ca/~hayward/papers/pawlhayw.pdf) |
| 2013 | 10×10, opening b9 | first player wins; dated 2013 on Hayward's course page and 2014 on his slides | — | Jakub Pawlewicz, Ryan B. Hayward and colleagues | [source](https://sites.ualberta.ca/~hayward/396/jem/hex.html) |

_Superseded rows stay in the table._

<a id="open-hex-10x10"></a>

## Open problem: Hex (10×10, remaining openings)

| | |
|---|---|
| Status | Partially solved |
| Solved so far | 9×9: every opening (weak). 10×10: 4 of the 50 openings that differ under rotation. The first player wins at the centre (f5, or e6 on the turned board) and at b9, and loses at the acute corner a1 and at the cell beside it on the first player's own edge |
| Next target | The other 46 openings on 10×10 |
| Barrier | compute: Parallel depth-first proof-number search. On 24 threads of a 12-core machine the 10×10 centre took 63 days 20 hours, and the hardest 9×9 opening (a6) took 110 days 14 hours (Pawlewicz and Hayward 2013, Table 1, approximate times; the abstract gives them as 63 and 111 days). The two losing openings were not searched: they follow from a proof that names no winning reply. |
| Latest result | [Pawlewicz & Hayward 2013](https://sites.ualberta.ca/~hayward/papers/pawlhayw.pdf) (2013) |
| Last checked | 2026-12-28 |
| Record | [data/open/hex-10x10.yaml](../data/open/hex-10x10.yaml) |

Searches for newer work:

- **2026-12-24** · Looked for: a complete 10×10 solution, after a December 2026 forum post said 10×10 without the swap rule is solved. Result: no paper, program or proof newer than 2013; the post's claim already follows from the f5 result, since one winning opening settles the game without swap.
- **2026-12-28** · Looked for: any 10×10 opening solved beyond these four. Result: none; Hayward's slides of June 2022 and July 2023 show the same four, and his course page of September 2026 still counts two solved wins.

## Engines

- [KataHex](../engines/katahex.md) (engine): third-party assessment, [source](https://www.hexwiki.net/index.php/KataHex)
- [MoHex 2.0 and Wolve (Benzene)](../engines/mohex.md) (engine): competition result, [source](https://webdocs.cs.ualberta.ca/~hayward/hex/)

## References

- [Jakub Pawlewicz & Ryan B. Hayward, "Scalable Parallel DFPN Search", Computers and Games (CG 2013), LNCS 8427, pp. 138-150, Springer 2014 (DOI 10.1007/978-3-319-09165-5_12) — solves all thirteen previously intractable 9×9 openings and the first 10×10 opening](https://webdocs.cs.ualberta.ca/~hayward/papers/pawlhayw.pdf)
- [Scalable Parallel DFPN Search — Springer (CG 2013), DOI 10.1007/978-3-319-09165-5_12](https://link.springer.com/chapter/10.1007/978-3-319-09165-5_12)
- [University of Alberta Computer Hex Research Group (April 2012 completion of all 9×9 openings)](https://webdocs.cs.ualberta.ca/~hayward/hex/)
- [Ryan Hayward, Hex course history (centre and b9 solved on 10×10 by 2013)](https://webdocs.cs.ualberta.ca/~hayward/355/jem/hex.html)
- [Ryan B. Hayward, "hex etc – open problems", talk slides, BIRS, 3-5 June 2022: on 10×10 the first player wins with b9 and e6 and loses with a1 and a2; the goal is all 50 openings (PDF p. 61; board diagram p. 55)](https://sites.ualberta.ca/~hayward/talks/hex.open.birs22.pdf)
- [Ryan B. Hayward, "Hex: centermost opening wins?", talk slides, NCM29, Aalborg, 3-7 July 2023: every winning 9×9 opening on a board diagram (PDF p. 46), and the four known 10×10 openings (p. 47; no cell names and no legend)](https://sites.ualberta.ca/~hayward/talks/hex.ncm29.pdf)
- [Philip Henderson, Broderick Arneson & Ryan B. Hayward, "Solving 8×8 Hex", IJCAI 2009, pp. 505-510 (precursor: all 8×8 openings solved by the same group/solver lineage)](https://webdocs.cs.ualberta.ca/~hayward/papers/solve8.pdf)
- [Hex (board game) — Wikipedia (secondary; summarizes solved board sizes 7×7-10×10 and the Nash strategy-stealing / Hex theorem)](https://en.wikipedia.org/wiki/Hex_(board_game))

## Resources

**Code**

- <https://github.com/cgao3/benzene-vanilla-cmake>

**Write-ups**

- <https://webdocs.cs.ualberta.ca/~hayward/publications.html>

## Notes

Jakub Pawlewicz and Ryan Hayward weakly solved 9×9 Hex by resolving every
opening move, completed in April 2012. Their Scalable Parallel Depth-First
Proof Number Search (SPDFPN)
solved all thirteen 9×9 openings that earlier solvers had left intractable
(the rest were already known), which settles the winner for each of the 81
starting cells. There is no value for every reachable position, so the
solution is weak.

SPDFPN is a shared-memory parallel version of the serial DFPN 1+ε method
(Pawlewicz and Lew), running on the Benzene Hex codebase. It schedules threads
with proof and disproof numbers alone, without Hex-specific heuristics, while
the underlying Hex solver uses virtual connections, inferior-cell pruning and
early win/loss detection. The hardest 9×9 opening (a6) took about 111 days of
cumulative computation with 24 threads on a hyperthreaded 12-core Xeon.
The separate scaling tests used a physical 24-core machine. The work also
produced the first solution of a single
10×10 opening, the centremost cell f5, in 63 days: Black wins.

This is the no-swap (no pie rule) game. Under the swap rule the second player
can take over a winning first move, which changes the practical game but
leaves the cell-by-cell opening values unchanged.

Earlier sizes came first. 7×7 was solved by Jing Yang, Simon Liao and Mirek
Pawlak (an explicit decomposition strategy, 2001-2002) and independently by a
full computer solve from Hayward, Björnsson, Johanson, Kan, Po and van
Rijswijck (2003). 8×8 fell to Henderson, Arneson and Hayward (IJCAI 2009, all
openings), followed by all 9×9 openings in April 2012. The 9×9 work was
presented at CG 2013 and published in the 2014 proceedings. At least two
winning 10×10 openings, the centre and b9, were solved by 2013.

Two sources differ on when Anatole Beck proved the second losing opening, the
cell beside the acute corner. Van Rijswijck's 2006 thesis (pp. 3 and 107)
dates both losing openings to 1969, citing Beck's chapter "Games" in
"Excursions into Mathematics" (Worth, 1969, pp. 317-387). The 7×7 paper
(p. 273) cites that chapter for the corner only, and for the cell beside it
cites Beck's "Appendix 2000" in the Millennium Edition of the same book
(A. K. Peters, 2000). Neither original was read.

Independently of any search, Hex on every n×n board is a first-player win, an
ultra-weak result. John Nash's strategy-stealing argument (c. 1949) combines
with the Hex theorem (Hein 1942, Nash, Gale) that Hex can never be a draw:
exactly one player connects. The argument proves the first player wins without
giving a winning move, and the 9×9 result is the constructive weak solution
for that size. Deciding an arbitrary generalized-Hex position is
PSPACE-complete (Even and Tarjan, 1976; Reisch showed Hex itself
PSPACE-complete, 1981), which is why explicit solving stalls around 9×9 to
10×10.

The primary paper cites no state-space or game-tree figure for 9×9. Surveys
give 11×11 Hex a state-space complexity of roughly 10^57 and a game-tree
complexity of roughly 10^98, and 9×9 is correspondingly smaller.
