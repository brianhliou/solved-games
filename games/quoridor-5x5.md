<!-- GENERATED from data/games/quoridor-5x5.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Quoridor (5×5)

[Race games](../families/race.md) · [all families](../README.md#families) · [data](../data/games/quoridor-5x5.yaml)

First player wins with 5 to 10 walls each; second player wins with 0 to 4

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Proof-number search |
| Year | 2026 |
| Solved by | Grant Slatton |
| Source | [Slatton 2026](https://grantslatton.com/solving-quoridor)\* |
| Board | 5×5, 5 to 10 walls a side |
| Evidence | self-archived\* |

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Rules solved

Each player has one pawn, starting in the middle of opposite edges, and races to reach the far side. A turn moves the pawn one square or places a wall two squares long. A pawn may jump over the other pawn. A wall may never cut off a pawn's last route to its goal.

[Full rules as solved](https://grantslatton.com/solving-quoridor)

## Variants

| Rules or board | Result | Strength | Source |
|---|---|---|---|
| 5×5, 5 to 10 walls each | First player wins | Weak | [Grant Slatton](https://grantslatton.com/solving-quoridor) |
| 5×5, 0 to 4 walls each | Second player wins | Weak | [Grant Slatton](https://grantslatton.com/solving-quoridor) |
| 6 wide, 5 high, 0 to 3 walls each | Second player wins | Weak | [Not-Ethan](https://github.com/Not-Ethan/barricades/blob/master/docs/superpowers/6x5-solved-results.md) |
| 6 wide, 5 high, 4 to 10 walls each, and 15 | First player wins | Weak | [Not-Ethan](https://github.com/Not-Ethan/barricades/blob/master/docs/superpowers/6x5-solved-results.md) |
| 8 wide, 3 high, 3 walls each | Draw | Weak | [Grant Slatton](https://grantslatton.com/solving-quoridor) |
| 9×9, 10 walls each (the standard game) | Not solved | — | — |

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2026-05-25 | 5×5 and most boards of up to 28 squares, 0 to 10 walls each | 5×5: second player wins with up to 4 walls, first player from 5 | Weak | Grant Slatton | [source](https://grantslatton.com/solving-quoridor) |
| 2026-06-10 | 6 wide, 5 high, 0 to 10 walls each | second player wins with up to 3 walls, first player from 4 | Weak | Not-Ethan | [source](https://github.com/Not-Ethan/barricades/blob/master/docs/superpowers/6x5-solved-results.md) |

_Superseded rows stay in the table._

## References

- [Grant Slatton, Solving Quoridor (2026), with the full table of boards and wall counts](https://grantslatton.com/solving-quoridor)
- [Not-Ethan, 6×5 Quoridor, Weakly Solved for 0-10 Walls (2026)](https://github.com/Not-Ethan/barricades/blob/master/docs/superpowers/6x5-solved-results.md)

## Resources

**Code**

- [quoridor-solving: reproduces Slatton's table (MIT)](https://github.com/grantslatton/quoridor-solving)
- [barricades: the 6×5 solver (no licence stated)](https://github.com/Not-Ethan/barricades)

## Notes

Quoridor was designed by Mirko Marchesi. The standard game, on 9×9 with 10
walls each, is unsolved.

On boards with an odd number of rows, jumping over the other pawn favours the
second player and moving first favours the first player. With few walls the
second player wins; on most of these boards the first player takes over once
there are enough walls. Slatton reports that every solved board with an even
number of rows is a first-player win at every wall count.

Some boards break the pattern. With 4 columns and 7 rows, the second player
wins with 0, 1 or 3 walls and the first player with 2, 4, 5 or 6; 7 to 10
walls are unsolved. With 7 columns and 3 rows the second player wins at every
wall count from 0 to 10.

Slatton's search is closely related to proof-number search. It looks up the
legality of each wall in a table of all 2,532,560 wall layouts of the 5×5
board. The 6×5 solver uses alpha-beta search and reports agreeing with the
published 5×5 results. Neither result has been refereed.
