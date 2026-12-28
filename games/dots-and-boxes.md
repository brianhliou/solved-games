<!-- GENERATED from data/games/dots-and-boxes.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Dots and Boxes

[Combinatorial game theory](../families/cgt.md) · [all families](../README.md#families) · [data](../data/games/dots-and-boxes.yaml)

*Also known as: Dots-and-Boxes, Dots and Dashes, Boxes, Pigs in a Pen, Squares, La Pipopipette.*

On the 5x5 (25-box) board the first player wins 13-12 (margin +1). Outcome is board-dependent: 4x4 and 4x5 are ties; 3x3 is a second-player win by 3.

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Alpha-beta + DB, Retrograde analysis |
| Year | 2014 |
| Solved by | William Fraser (5x5, program 'the Shark'); 4x4 by David Wilson (2010); 4x5 by Joseph K. Barker & Richard E. Korf (2011) |
| Source | [Fraser 2014](https://groups.google.com/g/rec.games.abstract/c/-z5Y9JRlZJ8)\* |
| Board | Rectangular grids, sized in boxes. Headline result is the 5x5 board (5x5 = 25 boxes, played on a 6x6 array of dots). Solved instances range from tiny boards up through 4x4 (Wilson), 4x5 (Barker & Korf) and 5x5 (Fraser). |
| Distance to result | 60 edge placements; 25 boxes on 5x5. Complete play fills every edge; one placement can capture two boxes. |
| Evidence | self-archived\* |

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

<a id="open-dots-and-boxes-5x6"></a>

## Open problem: Dots and Boxes (5×6 boxes)

| | |
|---|---|
| Status | Smaller board solved (unverified) |
| Solved so far | 5×5 boxes: first player wins 13–12 (announced in January 2014 for William Fraser's program the Shark; not independently verified) |
| Next target | The empty 5×6-box board: determine its perfect-play score and a strategy attaining it |
| Barrier | compute, storage: The 5×5 announcement gives roughly 30 trillion positions in the endgame database, which its author had worked on for about 8 years. Barker and Korf count 2 to the power p unscored positions for a board with p edges. By this list's own count 5×5 boxes have 60 edges and 5×6 boxes have 71. |
| Latest result | [Fraser 2014](https://groups.google.com/g/rec.games.abstract/c/-z5Y9JRlZJ8) (2014-01-17)\* |
| Last checked | 2026-12-28 |
| Record | [data/open/dots-and-boxes-5x6.yaml](../data/open/dots-and-boxes-5x6.yaml) |

**Unverified:** The original message on the Little Golem forum was not found. Its score, database size and opening coverage were checked against Phil Carmody's quotation, which does not name the message's author. It calls verification and publication the next steps, and neither was found. The 2011 short paper on 4×5 could not be opened on 2026-12-28; the 2012 paper reports the same result.

Searches for newer work:

- **2026-10-25** · Looked for: Results beyond Fraser's 2014 announcement, using Dots and Boxes solved 5x6 6x6 Fraser, Dots-and-Boxes solved 6 Fraser, and Dots and Boxes solved 2025 2026; also checked the 2025 Games of No Chance survey. Result: No exact solution of an empty 5×6-box or larger square board was found. The survey still reports Fraser's 5×5 claim. Search results included BoxesZero (2025), a playing agent with additional endgame theory, without a larger empty-board solution.
- **2026-12-28** · Looked for: an empty board larger than 5×5 boxes solved, or a second solution of 5×5, by web search and in OpenAlex for Dots and Boxes papers since 2014; also section C1 of the 2025 survey. Result: none. The survey still reports 5×5 as Fraser's claim. By their abstracts, BoxesZero (2025) and Dotsformer (2026) are playing programs.

## Engines

- [Dabble](../engines/dabble.md) (engine): match result, [source](https://www.dianneandpaul.net/PRsBoxes/)
- [PRsBoxes](../engines/prsboxes.md) (engine): match result, [source](https://www.dianneandpaul.net/PRsBoxes/)

## References

- [William Fraser, "Dots at 5x5 solved!" announcement (rec.games.abstract / Little Golem, Jan 2014) — the Shark, first player wins 13-12](https://groups.google.com/g/rec.games.abstract/c/-z5Y9JRlZJ8)
- [Barker & Korf, "Solving Dots-And-Boxes," Proc. AAAI-12 (full paper; solves 4x5 as a tie, alpha-beta)](https://cdn.aaai.org/ojs/8144/8144-13-11671-1-2-20201228.pdf)
- [Barker & Korf, "Solving 4x5 Dots-And-Boxes," Proc. AAAI-11 (short paper; 4x5 is a tie)](https://cdn.aaai.org/ojs/8046/8046-13-11574-1-2-20201228.pdf)
- [David Wilson, Dots-and-Boxes Analysis Results (per-board margin tables: 3x3 = -3, 4x4 = 0, 5x5 = +1); archived copy, the original site is gone](https://web.archive.org/web/20220819161638/https://wilson.engr.wisc.edu/boxes/results.shtml)
- [5x5 Dots and Boxes solved (BoardGameGeek discussion, secondary)](https://boardgamegeek.com/thread/1105496/5x5-dots-and-boxes-solved)
- [Dots and boxes — Wikipedia (secondary)](https://en.wikipedia.org/wiki/Dots_and_boxes)

## Resources

**Write-ups**

- <https://groups.google.com/g/rec.games.abstract/c/-z5Y9JRlZJ8>

## Notes

Dots and Boxes (M. E. Lucas's 1889 "La Pipopipette") is an impartial scoring
game. Players take turns drawing edges on a grid of dots, and completing a
box's fourth side captures it and grants another move; most boxes wins.
Because score decides the winner, with no normal-play last-move rule,
Sprague-Grundy theory does not apply, which makes solving harder than for
ordinary impartial games. The general game is PSPACE-complete (Buchin et al.,
2021), so only small boards are solved by exhaustive computation.

Board sizes are stated in boxes, the solvers' convention: an NxM game has N*M
boxes and is played on an (N+1)x(M+1) array of dots. The headline "5x5 boxes"
game uses 6x6 dots, and differs from the casual "5x5 dots," which is 4x4
boxes. Several secondary write-ups conflate the two and wrongly call the
headline game a tie.

William Fraser solved the 5x5 (25-box) board with his program "the Shark,"
announced in January 2014. The first player wins 13-12, a margin of +1, and
David Wilson's results table likewise lists the 5x5 game value as +1. Fraser
built an endgame database of roughly 30 trillion (~3x10^13) positions over
years and combined it with a small opening book (fewer than ~400,000
positions) feeding a forward proof search, an alpha-beta and endgame-database
method. The Shark proved eight symmetric copies of a single winning opening
move. Fraser suspected many more opening moves also win, possibly all 60, but
proved only that one.

The solution is weak: a winner and a concrete winning strategy from the
standard start, backed by a deep endgame tablebase, with no value for every
reachable position of the full 5x5 game. Fraser's announcement is the
originating source, corroborated by Wilson's results page.

Smaller boards are solved too (margins from Wilson's results page: positive
means the first player wins, negative the second, 0 a tie). 3x3 (9 boxes) is a
second-player win by 3, found by Wilson with retrograde analysis; Berlekamp's
book shows the second player can force a win by 1, but with best play the
margin is 3. 3x5 "American" (15 boxes) is a second-player win by 1 (Wilson).
4x4 (16 boxes) is a tie, with loony-move analysis showing the second player
can be forced to make the first loony move and that symmetric play loses for
them. Wilson solved it around 2010 by retrograde analysis, and Barker and Korf cite it as "Wilson 2010."

4x5 (20 boxes) is a tie, solved by Joseph K. Barker and Richard E. Korf (AAAI
2011 short paper; AAAI 2012 full paper) with an alpha-beta solver using chain
analysis, transposition tables and symmetry reductions. The board has 49 edges
and ~5.6x10^14 unscored states. Their solver ran ~9-10 days, where they
estimated Wilson's retrograde solver would have needed ~130 days and 8 TB. Barker
and Korf called it the largest game solved to date.
