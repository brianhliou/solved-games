<!-- GENERATED from data/games/mijnlieff.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Mijnlieff

[Alignment & m,n,k games](../families/alignment.md) · [all families](../README.md#families) · [data](../data/games/mijnlieff.yaml)

| | |
|---|---|
| Result | Second player wins |
| Strength | Weak |
| Method | Alpha Beta Search |
| Year | 2023 |
| Solved by | Kate Morley; independently published by Francesco Righini (2025) |
| Source | [Morley 2023; Righini 2025](https://iamkate.com/data/mijnlieff/) |
| Board | 4×4, eight tiles a side (two each of Puller, Pusher, Straight and Diagonal) |
| Evidence | refereed |

## Rules solved

Players take turns placing a tile, starting on an edge square. Each tile limits where the opponent may play next: beside it (Puller), away from it (Pusher), in its row or column (Straight), or on its diagonals (Diagonal). A player who cannot place a tile passes, and the opponent may then play anywhere. The game ends when a player has no tiles left at the start of their turn. The most lines of three wins; a line of four counts as two.

[Full rules as solved](https://iamkate.com/data/mijnlieff/)

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2023-05-14 | 4×4, standard board | second player wins; open solver published | Weak | Kate Morley | [source](https://github.com/KateMorley/mijnlieff-solver) |
| 2025-06-19 | 4×4, standard board | second player wins; a variant proposed in the paper is a draw | Weak | Francesco Righini | [source](https://doi.org/10.1177/13896911251350090) |

_Superseded rows stay in the table._

## References

- [Kate Morley, Mijnlieff solution: a win for the second player (solver published 14 May 2023)](https://iamkate.com/data/mijnlieff/)
- [Francesco Righini, Mijnlieff Solved, ICGA Journal, 2025](https://doi.org/10.1177/13896911251350090)

## Resources

**Code**

- [mijnlieff-solver: solves the game in about a minute (Rust, CC0)](https://github.com/KateMorley/mijnlieff-solver)

## Notes

Mijnlieff was designed by Andy Hopwood.

Two authors have published the same result. Kate Morley's open solver
dates from May 2023 and searches 1,132,845,697 games. Francesco Righini's
2025 paper uses a modified alpha-beta search and also proposes a variant
that is a draw with perfect play.

Morley describes the second player's replies. Seven of the eight possible
first moves let the second player take a central square, and a Pusher there
wins. The eighth is a Straight in a corner, which is answered with a Straight
in another corner.

Only the abstract of the 2025 paper was read; the full text is paywalled.
