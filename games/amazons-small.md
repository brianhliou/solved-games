<!-- GENERATED from data/games/amazons-small.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Amazons (small boards)

[Combinatorial game theory](../families/cgt.md) · [all families](../README.md#families) · [data](../data/games/amazons-small.yaml)

*Also known as: Game of the Amazons, El Juego de las Amazonas, Amazons.*

First player wins on 5x6 (and on 5x5, 4x5, 5x4, 4x6, 4x7); 6x4 and 4x4 are second-player wins

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Alpha-beta + DB, Retrograde analysis, Depth-first PNS, Mathematical proof |
| Year | 2012 |
| Solved by | Jiaxing Song and Martin Müller (5x6 and other rectangular boards); Martin Müller (5x5, 2001) |
| Source | [Song et al. 2012](https://webdocs.cs.ualberta.ca/~mmueller/ps/2014/2014-TCIAIG-amazons_solver-preprint.pdf) |
| Board | 5x6 rectangular grid (headline); also solved: 4x4, 5x5, 4x5, 5x4, 4x6, 4x7, 6x4 |

<a id="open-amazons-10x10"></a>

## Open problem: Amazons (10×10)

| | |
|---|---|
| Status | Smaller board solved (unverified) |
| Solved so far | 5×6 (first player wins), with 4×5, 5×4, 4×6 and 4×7 (first player) and 6×4 (second player) (paper dated March 2014, print issue March 2015); 5×5 (2001) |
| Next target | The standard 10×10 start, with the 6×5 and 6×6 starts as intermediate targets |
| Barrier | branching, compute: Müller and Tegos count over 2,000 possible first moves on the 10×10 board and several hundred legal moves during most of the game. They call 6×6 much harder than 5×5. The largest published proof is for 5×6. |
| Latest result | [Song & Müller 2015](https://web.archive.org/web/2025/https://webdocs.cs.ualberta.ca/~mmueller/ps/2015/2015-Solve-Amazons.pdf) (2015-03) |
| Last checked | 2026-12-28 |
| Record | [data/open/amazons-10x10.yaml](../data/open/amazons-10x10.yaml) |

**Unverified:** Song and Müller's paper itself could not be opened. Its results were checked against the abstract in the OpenAlex record, which dates it 13 March 2014, and its print issue, March 2015, against the Crossref record. The proof-tree checker and the four amazons a side on these boards come from earlier readings of search-indexed text. Müller's pages moved in September 2026 and the paper, his Amazons pages and the 2023 slides were not at the new address on 2026-12-28; the links here go to archived copies, which were not opened.

Searches for newer work:

- **2026-10-25** · Looked for: Amazons solved 6x6; Amazons 6x6 solving Müller; Amazons solved 2025; Amazons solved 2026; Amazons 10×10 solved. Checked indexed text of Müller's research page and later solving-challenge slides. Result: No later solution of the standard 6×5, 6×6 or 10×10 start was found. Müller's research page describes an unfinished 6×5 attempt, and his 2023 challenge slides still name 6×5 and 6×6 as targets. Direct access to these author-hosted pages and slides failed.
- **2026-12-28** · Looked for: a solution of the 6×5, 6×6 or 10×10 start, by web search and in OpenAlex for papers on Amazons since 2023. Result: none; the papers since 2023 are about playing programs. Search-indexed text of Müller's pages still describes 6×5 as an unfinished attempt and 6×6 as out of reach.

## Engines

- [Fairy-Stockfish](../engines/fairy-stockfish.md) (engine): competition result, [source](https://github.com/fairy-stockfish/Fairy-Stockfish/wiki/Tournament-results)
- [Galvanise Zero (gzero)](../engines/galvanise-zero.md) (engine): competition result, [source](https://github.com/richemslie/galvanise_zero)
- [Invader](../engines/invader.md) (engine): competition result, [source](https://www.csun.edu/~lorentz/amazon.htm)

## References

- [J. Song and M. Müller, An Enhanced Solver for The Game of Amazons (preprint PDF), IEEE TCIAIG 7(1):16-27, dated March 2014, print issue March 2015](https://webdocs.cs.ualberta.ca/~mmueller/ps/2014/2014-TCIAIG-amazons_solver-preprint.pdf)
- [OpenAlex record of the same paper, with its abstract: the winner on each board except 4x4 (IEEE TCIAIG 7(1), pp. 16–27, dated 13 March 2014)](https://api.openalex.org/works/doi:10.1109/TCIAIG.2014.2309077)
- [Crossref record of the same paper: print issue March 2015](https://api.crossref.org/works/10.1109/TCIAIG.2014.2309077)
- [An Enhanced Solver for the Game of Amazons, IEEE Transactions on Computational Intelligence and AI in Games (IEEE Xplore)](https://ieeexplore.ieee.org/document/6766782/)
- [J. Song, An Enhanced Solver for the Game of Amazons (MSc thesis, University of Alberta, 2013)](https://ualberta.scholaris.ca/items/6175488e-cf76-4e98-b51c-799cf1c9e9fc)
- [M. Müller and T. Tegos, Experiments in Computer Amazons (2002)](https://library.slmath.org/books/Book42/files/muller.pdf)
- [M. Müller, Solving 5x5 Amazons (GPW 2001) — talk slides; paper in GPW 2001, pp. 64-71](https://webdocs.cs.ualberta.ca/~mmueller/cgt/talks/2001-5x5GPW-talk.pdf)
- [Research Related to the Game of Amazons (Martin Müller, summary page)](http://webdocs.cs.ualberta.ca/~mmueller/amazons/)
- [Game of the Amazons (Wikipedia, secondary)](https://en.wikipedia.org/wiki/Game_of_the_Amazons)

## Resources

**Write-ups**

- <http://webdocs.cs.ualberta.ca/~mmueller/amazons/>

## Notes

In Amazons each turn a player moves an amazon like a chess queen and then
shoots an arrow from it, which blocks a square for the rest of the game. The
last player able to move wins, so there are no draws. The full game, 10x10
with 4 amazons a side, is far from solved; only small rectangular boards are.

Those solutions come from exhaustive search backed by bounds from
combinatorial game theory. Each gives the value of the start with a winning
strategy proved by the search tree, which is a weak solution; there is no
tablebase of all reachable positions. The headline board is 5x6 (4 amazons a
side, standard corner setup), a first-player win proved by Jiaxing Song and
Martin Müller in 2012, described in their IEEE TCIAIG paper (dated March 2014;
volume 7, issue 1, printed March 2015) and Song's 2013 MSc thesis.

On the standard 4-amazon corner setup, 4x4 is a second-player win, reported
by Müller and Tegos in 2002. 5x5 is a first-player
win (Müller, GPW 2001, proven 4 Jan 2001). Song and Müller found
4x5, 5x4, 4x6, 4x7 and 5x6 first-player wins and 6x4 a second-player win.
Narrow, tall boards such as 4x5 favour the first player through an early blocking move,
while their transposes (5x4, 6x4) are harder and can flip the result. The
authors state that no other board sizes, queen counts or starting setups had
published solutions when they wrote.

The solver uses combinatorial-game-theory bounds (thermographs,
infinitesimals) to prune and to find wins early, endgame databases for
territories and "blocker territories" built by retrograde analysis, and a
df-pn (depth-first proof-number) solver over the full board. Generalized n x n
Amazons from an arbitrary position is PSPACE-complete (Furtak, Kiyomi, Uno and
Buro, 2005), and deciding simple Amazons endgames is NP-equivalent (Buro,
2001), which is why only tiny boards are solved.

Song and Müller's paper, Song's thesis and Müller's pages could not be opened on
28 December 2026. That day the winner on each board was checked against the
paper's abstract in the OpenAlex record (all but 4x4) and Müller and Tegos's
paper (4x4 and 5x5, p. 259). The 2012 date of the 5x6 proof, the statement
that no other board sizes, queen counts or starting setups had published
solutions, the amazons a side, the setup, the day of the 5x5 proof and the
remarks on board shape were not checked again.
