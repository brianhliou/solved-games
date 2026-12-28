<!-- GENERATED from data/games/breakthrough-6x5.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Breakthrough (6×5)

[Capture & board control](../families/capture.md) · [all families](../README.md#families) · [data](../data/games/breakthrough-6x5.yaml)

The second player can force a win from the standard starting position.

| | |
|---|---|
| Result | Second player wins |
| Strength | Weak |
| Method | Proof-number search, Knowledge-based |
| Year | 2011 |
| Solved by | Abdallah Saffidine, Nicolas Jouandeau and Tristan Cazenave |
| Source | [Saffidine et al. 2011](https://www.lamsade.dauphine.fr/~cazenave/papers/solving.pdf) |
| Board | 6 columns × 5 rows; each player starts with two rows of pawns |
| Evidence | refereed |

<a id="open-breakthrough-8x8"></a>

## Open problem: Breakthrough (8×8)

| | |
|---|---|
| Status | Smaller board solved (unverified) |
| Solved so far | 6×6 starting position: first-player win (published 2026); 5×6 and 4×7: first-player wins (2024); 6×5: second-player win (2011) |
| Next target | The standard 8×8 starting position, with two rows of pawns per player |
| Barrier | compute, storage: Saffidine, Jouandeau and Cazenave bound the state space of a board m wide and n high by 2^(2m) × 3^((n−2)m), and call the bound loose on larger boards. The formula counts the ways to fill the squares with no pawn on its goal row. On 6×6, Considine's unfinished solution of 2024 already included more than 7×10^15 reachable positions (p. 9), in sets built ply by ply from the start. The 6×6 proof already combined endgame tablebases, race patterns and parallel proof-number search. |
| Latest result | [Björnsson et al. 2026](https://journals.sagepub.com/doi/abs/10.1177/13896911261430592) (2026-03-25) |
| Last checked | 2026-12-28 |
| Record | [data/open/breakthrough-8x8.yaml](../data/open/breakthrough-8x8.yaml) |

**Unverified:** The 2026 paper could not be opened, and neither could the publisher's page or Maastricht University's record. Its result, methods, authors and dates were checked in the Crossref and OpenAlex records, which carry the abstract. Wikipedia lists a May 2025 Reykjavik University thesis by Kristinn Vikar Jónsson with the same title; it could not be opened, so whether it already gave the 6×6 result is not known here. Considine's 7×10^15 positions for 6×6 are more than the 2011 formula allows for that board; his preprint does not say whether a position met at several plies is counted more than once.

Searches for newer work:

- **2026-10-25** · Looked for: Breakthrough solved 8x8 6x5 7x7 solution; Solving Breakthrough for the 6×6 Board; Breakthrough solved 7x7 2026; Breakthrough 8x8 solved Björnsson. Checked the 2026 journal abstract and university record. Result: Found the refereed 2026 publication proving a first-player win on 6×6, beyond the catalog's 6×5 record. No subsequent solution of 7×7 or 8×8 was found.
- **2026-12-28** · Looked for: a solution of 7×7, 8×8 or any board larger than 6×6, by web search and in OpenAlex for Breakthrough papers since 2025. Result: none; the 2026 paper's abstract calls 6×6 the largest board solved to date.

## Engines

- [Fairy-Stockfish](../engines/fairy-stockfish.md) (engine): competition result, [source](https://github.com/fairy-stockfish/Fairy-Stockfish/wiki/Tournament-results)
- [Galvanise Zero (gzero)](../engines/galvanise-zero.md) (engine): competition result, [source](https://github.com/richemslie/galvanise_zero)

## References

- [Saffidine, Jouandeau and Cazenave, Solving Breakthrough with Race Patterns and Job-Level Proof Number Search (ACG 2011; LNCS 7168, pp. 196–207, 2012)](https://www.lamsade.dauphine.fr/~cazenave/papers/solving.pdf)
- [Springer publication record for the 2012 proceedings chapter](https://link.springer.com/chapter/10.1007/978-3-642-31866-5_17)
- [Tristan Cazenave's publication list, listing the report under November 2011](https://www.lamsade.dauphine.fr/~cazenave/)

## Notes

Breakthrough is a pawn race. Each player starts with two rows of pawns and
tries to reach the opposite back row. Pawns move one square straight or
diagonally forward. Straight moves require an empty square; diagonal moves
can capture an opposing pawn.

Saffidine, Jouandeau and Cazenave solved the starting position on a board six
columns wide and five rows high. Their parallel proof-number search uses
another proof-number search for each remote job, with workers returning
partial results to guide the main search. Handwritten race patterns let the
solver recognize winning positions before reaching the end of play.

The second player wins. One reported run took 25,638 seconds with 64 clients.
The result appears in the [paper's conclusion](https://www.lamsade.dauphine.fr/~cazenave/papers/solving.pdf).
