<!-- GENERATED from data/games/chinese-checkers-2p.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Chinese checkers (2 players, 6×6 board, 6 pieces each)

[Race games](../families/race.md) · [all families](../README.md#families) · [data](../data/games/chinese-checkers-2p.yaml)

*Also known as: Sternhalma (2 players), TiaoQi.*

| | |
|---|---|
| Result | First player wins |
| Strength | Strong |
| Method | Retrograde analysis |
| Year | 2019 |
| Solved by | Nathan R. Sturtevant |
| Source | [Sturtevant 2019](https://doi.org/10.1007/978-3-030-65883-0_13) |
| Board | 6×6 diamond of cells (the middle of the star), 6 pieces a side in opposite corners |
| State space | 2,313,100,389,600 |
| Evidence | refereed |

## Rules solved

Two players start in opposite corners of a diamond-shaped board and race to fill the other's corner. A turn is one step to an adjacent cell, or a chain of hops, each over a single piece of either colour. Nothing is captured. A player wins when their goal corner is full and at least one of the pieces there is theirs.

Rulings that could change the answer:

- A corner counts as filled even if some of the pieces in it belong to the player who started there.
- Sealing off a goal corner is illegal, and so is a move that fills the opponent's goal for them.
- A repeated position is a draw.

[Full rules as solved](https://doi.org/10.1007/978-3-030-65883-0_13)

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2019 | 7×7 board, 1 to 4 pieces each | first player wins at each count; 63,136,929,240 positions with 4 pieces | Strong | Nathan R. Sturtevant | [source](https://doi.org/10.1007/978-3-030-65883-0_13) |
| 2019 | 5×5 board, 6 pieces each | first player wins; 9,610,154,400 positions | Strong | Nathan R. Sturtevant | [source](https://doi.org/10.1007/978-3-030-65883-0_13) |
| 2019 | 6×6 board, 6 pieces each | first player wins; 2,313,100,389,600 positions | Strong | Nathan R. Sturtevant | [source](https://doi.org/10.1007/978-3-030-65883-0_13) |
| 2026-12-20 | 6×6 board, 6 pieces each (second solve) | first player wins; same number of positions, slightly different win, draw and illegal counts | Strong | David Y. Liu | [source](https://arxiv.org/abs/2612.35534) |

_Superseded rows stay in the table._

## References

- [Nathan R. Sturtevant, On Strongly Solving Chinese Checkers, Advances in Computer Games 2019 (LNCS, 2020)](https://doi.org/10.1007/978-3-030-65883-0_13)
- [The same paper, free copy (Internet Archive)](https://web.archive.org/web/20240508005115/https://webdocs.cs.ualberta.ca/~nathanst/papers/sturtevant2019chinesecheckers.pdf)
- [Nathan R. Sturtevant, publications page, with a later note on the paper's table](https://www.movingai.com/pubs.html)
- [David Y. Liu, TiaoQi: A Solved Game as Exact Ground Truth for Concept Discovery and Its Validators (preprint, 2026)](https://arxiv.org/abs/2612.35534)

## Notes

The full game for two players uses a 9×9 diamond with 10 pieces a side and is
unsolved. The next size up from this one, 7×7 with 6 pieces a side, has
170,503,381,976,928 positions and is also unsolved.

The state-space figure counts every placement of the pieces with either side
to move. Of the 6×6 positions, the paper lists 1,898,692,650 as illegal and
5,199,820,604 as draws; wins and losses split the rest evenly.

David Y. Liu solved the 6×6 board again in 2026 and agrees on the winner and
the number of positions. Liu's counts are 1,979,450,250 illegal and
5,181,409,122 drawn. The difference comes from a detail of the rule about
sealed goal corners.

Sturtevant's publications page says a different solver has since confirmed
the 6×6 results, and that the paper's row for the 4×4 board with 6 pieces
appears to contain a copying error. That row is left out here.

The three-player game has its own page.
