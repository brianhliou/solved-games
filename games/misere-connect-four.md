<!-- GENERATED from data/games/misere-connect-four.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Misère Connect Four

[Alignment & m,n,k games](../families/alignment.md) · [all families](../README.md#families) · [data](../data/games/misere-connect-four.yaml)

The second player wins by always playing in an even-numbered row, directly above the first player's last piece.

| | |
|---|---|
| Result | Second player wins |
| Strength | Weak |
| Method | Mathematical proof |
| Year | 2024 |
| Solved by | Robert J. Steele and Daniel B. Larremore |
| Source | [Steele & Larremore 2025](https://doi.org/10.1177/13896911251342484) |
| Board | 7 columns × 6 rows |
| Distance to result | The first player loses by move 37 at the latest. |
| Evidence | refereed |

## Rules solved

Played like Connect Four: players take turns dropping a piece into a column. The first player to get four in a row, in any direction, loses.

[Full rules as solved](https://arxiv.org/abs/2410.05551)

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2024-10 | 7×6 board, and Misère Connect k on every board size | second player wins on 7×6; on other boards it can be a first-player win, a second-player win or a draw | Weak | Robert J. Steele and Daniel B. Larremore | [source](https://arxiv.org/abs/2410.05551) |
| 2025-06-02 | 7×6 board, and Misère Connect k on every board size | the same results, refereed | Weak | Robert J. Steele and Daniel B. Larremore | [source](https://doi.org/10.1177/13896911251342484) |

_Superseded rows stay in the table._

## References

- [Robert J. Steele & Daniel B. Larremore, Misère Connect Four is Solved, ICGA Journal, 2025](https://doi.org/10.1177/13896911251342484)
- [The same paper, free on arXiv (2410.05551)](https://arxiv.org/abs/2410.05551)

## Notes

The winning strategy can be played from memory. The first player has to open
in row 1. The second player then plays on top of that piece, in row 2, and
keeps answering directly above. The first player only ever gets odd rows and
the second only even rows.

With one player in the odd rows and the other in the even rows, no vertical
or diagonal four can appear. Each of the second player's pieces sits on one
of the first player's, so any horizontal four belongs to the first player
first. The columns fill up, and the first player has to complete four along
the bottom row.

The paper solves the general game, Misère Connect k, on boards of every
width and height. For k of 3 or more, the second player wins on every board
of even height that is at least k wide.
