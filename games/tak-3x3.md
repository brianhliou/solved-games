<!-- GENERATED from data/games/tak-3x3.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Tak (3×3)

[Connection games](../families/connection.md) · [all families](../README.md#families) · [data](../data/games/tak-3x3.yaml)

First player (White) wins from every starting position

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Alpha Beta Search, Knowledge-based |
| Year | 2016 |
| Solved by | Joshua Achiam (2016); extended to every starting position by Joseph E. Marrow (2025) |
| Source | [Achiam 2016; Marrow 2025](https://arxiv.org/abs/2509.05844) |
| Board | 3×3, 10 stones a side, no capstones |
| Evidence | preprint |

## Rules solved

Players try to build a road: a connected line of their own stones joining two opposite sides of the board. A turn places a stone on an empty square, flat or standing, or moves a stack the player controls in a straight line, dropping at least one stone on each square. Flat stones count for a road and can be covered. Standing stones block and do not count. If the board fills or a player runs out of stones, the player with more flat stones on top wins.

Rulings that could change the answer:

- Each player's first turn places one of the opponent's stones flat.

[Full rules as solved](https://arxiv.org/abs/2509.05844)

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2016-05-10 | 3×3, Black started in a corner | first player (White) forced win | Weak | Joshua Achiam | [source](https://github.com/jachiam/tak-ai/blob/master/3x3/black-in-corner/black-in-corner-soln.md) |
| 2025-09-06 | 3×3, every other starting position | first player (White) forced win | Weak | Joseph E. Marrow | [source](https://arxiv.org/abs/2509.05844) |

_Superseded rows stay in the table._

<a id="open-tak-4x4"></a>

## Open problem: Tak (4×4)

| | |
|---|---|
| Status | Smaller board solved |
| Solved so far | 3×3: first player (White) forced win |
| Next target | 4×4 |
| Barrier | storage: Stacks make positions hard to hash and the 4×4 state space is not known. Measure a sample before estimating the solve. |
| Latest result | [Achiam 2016; Marrow 2025](https://arxiv.org/abs/2509.05844) (2025-09-06) |
| Last checked | 2026-12-28 |
| Record | [data/open/tak-4x4.yaml](../data/open/tak-4x4.yaml) |

Searches for newer work:

- **2026-10-17** · Looked for: web searches "Tak 4x4 solved" and "Tak 5x5 solved". Result: no solver or result for 4×4 or 5×5.
- **2026-12-28** · Looked for: a 4×4 or 5×5 solution, a newer version of Marrow's paper, and Tak solvers on GitHub, by web search. Result: none; Marrow's paper still has one version, and the only solved boards found are 3×3.

## Engines

- [Tiltak](../engines/tiltak.md) (engine): match result, [source](https://github.com/MortenLohne/tiltak)

## References

- [Joseph E. Marrow, The 3×3 Solution to the Game of Tak (preprint, 2025), Theorem 3](https://arxiv.org/abs/2509.05844)
- [Joshua Achiam, Solution to 3x3 Tak: Opening by Putting Black in a Corner (2016)](https://github.com/jachiam/tak-ai/blob/master/3x3/black-in-corner/black-in-corner-soln.md)

## Resources

**Write-ups**

- [Achiam's solution, with the winning lines](https://github.com/jachiam/tak-ai/blob/master/3x3/black-in-corner/black-in-corner-soln.md)

## Notes

Tak was designed by James Ernest and Patrick Rothfuss.

Achiam chose the first few moves by expert play and used an alpha-beta search
for the rest. The longest line runs 15 plies. Achiam notes that starting
Black in a corner wins but is not the fastest win.

White chooses where Black's first stone goes, and Achiam answers every Black
reply to the corner, so the 2016 result settles the game under the usual
rules. Marrow solves the starting positions that Achiam left out and repeats
Achiam's solution in an appendix, so White wins wherever the first two
stones go.

Neither solution has been replayed by an independent program for this page.
The 4×4 board is an open problem.
