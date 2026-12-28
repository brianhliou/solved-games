<!-- GENERATED from data/games/domineering.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Domineering

[Combinatorial game theory](../families/cgt.md) · [all families](../README.md#families) · [data](../data/games/domineering.yaml)

*Also known as: Crosscram, Stop-Gate, Dominoes (Berlekamp-Conway-Guy).*

First player (the player to move) wins on 11x11 (and on 2x2, 3x3, 4x4, 6x6, 7x7, 8x8, 9x9, 10x10); 1x1 and 5x5 are second-player wins.

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Knowledge-based, Mathematical proof |
| Year | 2016 |
| Solved by | Jos W. H. M. Uiterwijk (11x11, program MUDoS); earlier instances by Breuker, Uiterwijk & van den Herik (8x8, 2000), Nathan Bullock (10x10, 2002); rectangular families by Lachmann, Moore & Rapaport |
| Source | [Uiterwijk 2016](https://arxiv.org/abs/1602.05404) |
| Board | Square and rectangular grids; headline result is 11x11. Solved instances range from 1x1 up to 11x11 squares plus many m x n rectangles. |
| Distance to result | Up to 60 plies on 11x11 (a full 11x11 board holds at most 60 dominoes); exact principal-variation length not published as a single figure. |

<a id="open-domineering-12x12"></a>

## Open problem: Domineering (12×12)

| | |
|---|---|
| Status | Smaller board solved |
| Solved so far | Every square board through 11×11 (2016): the player who moves first wins on 11×11 and on every smaller square except 1×1 and 5×5; some larger rectangles are also classified |
| Next target | The empty 12×12 square under normal play |
| Barrier | compute, algorithmic: Uiterwijk's 11×11 proof investigated 259,689,994,008 nodes and took 174 days and 15 hours on a standard desktop computer; the same program solved 10×10 in 21 minutes. The paper gives no estimate for 12×12. Its table lists that board only as a win for either the first or the second player. |
| Latest result | [Uiterwijk 2016](https://arxiv.org/pdf/1602.05404) (2016-02-17) |
| Last checked | 2026-12-28 |
| Record | [data/open/domineering-12x12.yaml](../data/open/domineering-12x12.yaml) |

Searches for newer work:

- **2026-10-25** · Looked for: Domineering 12x12 solved; Domineering 12 × 12 solved; Domineering solved 2024 2025 2026. Also checked the Domineering section of Nowakowski's 2025 Unsolved Problems in Combinatorial Games. Result: No solution of the empty 12×12 square or a larger square was found. The survey cites the 2016 11×11 result and rectangular-board work. Search results for 12×12 included playing programs and playable variants, without a starting-position proof.
- **2026-12-28** · Looked for: a solution of 12×12 or a larger square, by web search and in OpenAlex for Domineering papers since June 2016; also section B11 of the 2025 survey. Result: none. The survey cites the 11×11 result and nothing on 12×12.

## Engines

- [Obsequi](../engines/obsequi.md) (solver): perfect play, [source](https://doi.org/10.3233/ICG-2002-25202)

## References

- [11 x 11 Domineering Is Solved: The First Player Wins (J. W. H. M. Uiterwijk, Computers and Games 2016 / arXiv:1602.05404)](https://arxiv.org/abs/1602.05404)
- [Solving 8x8 Domineering (D. M. Breuker, J. W. H. M. Uiterwijk, H. J. van den Herik, Theoretical Computer Science 230 (2000) 195-206)](https://research.tilburguniversity.edu/en/publications/solving-8x8-domineering-the-first-computer-olympiad)
- [Domineering: Solving Large Combinatorial Search Spaces (N. Bullock, ICGA Journal 25(2):67–84, 2002)](https://doi.org/10.3233/ICG-2002-25202)
- [Who Wins Domineering on Rectangular Boards? (M. Lachmann, C. Moore, I. Rapaport, MSRI / More Games of No Chance, 2002)](https://arxiv.org/html/math/0006066)
- [Perfectly Solving Domineering Boards (J. W. H. M. Uiterwijk, Computer Games, 2014, pp. 97–121)](https://www.researchgate.net/publication/266684912_Perfectly_Solving_Domineering_Boards)
- [Domineering — Wikipedia (secondary; consolidated table of solved sizes)](https://en.wikipedia.org/wiki/Domineering)

## Resources

**Write-ups**

- <https://en.wikipedia.org/wiki/Domineering>

## Notes

Domineering was invented by Göran Andersson and popularized by Martin Gardner
(1974) and Berlekamp, Conway and Guy's "Winning Ways." It is a partizan
combinatorial game: Vertical (Left) places 2x1 dominoes upright and Horizontal
(Right) places 1x2 dominoes flat on a grid, and the player unable to move
loses.

Jos Uiterwijk solved 11x11 in 2016 with his program MUDoS: the player who
moves first wins, whether that is Vertical or Horizontal. The proof searched
259,689,994,008 nodes over almost half a year on a single desktop. MUDoS
combines search and a transposition table with rules based on the number of
safe moves each player has left. Endgame databases were tried only in a
preliminary experiment, not in the 11x11 proof. It also re-solved
boards up to 10x10 far faster and settled several rectangular boards that had
been open.

The solution is weak: a winner and a concrete winning strategy from the empty
board, with no table of combinatorial values for every reachable 11x11
position. Small boards and many m x n cases do have full value analyses, but
the large square solutions are search proofs.

The smaller square boards are solved too: 1x1 and 5x5 are second-player wins,
and 2x2, 3x3, 4x4, 6x6, 7x7, 8x8, 9x9 and 10x10 are first-player wins. 8x8 was
solved by Breuker, Uiterwijk and van den Herik (2000, alpha-beta with
transposition tables, Theoretical Computer Science 230:195-206), 9x9
around 2000 with an improved version of Domi, the program that group
developed, and 10x10 by Nathan Bullock (2002, ICGA Journal 25(2):67–84).

For rectangles, Lachmann, Moore and Rapaport ("Who Wins Domineering on
Rectangular Boards?", More Games of No Chance, 2002) classified the winners
for all lengths at widths 2, 3, 5 and 7. For widths 4, 9 and 11 they gave
bounds and proved the existence of polynomial-time playing strategies.

Uiterwijk's "Perfectly Solving Domineering Boards" (2014) gives further
rectangular families, with Vertical moving first. Every 2k x n board with
n = 3, 5, 7, 9 or 11 is a win for Vertical. The paper also proves families
of m x 2k boards won by Horizontal.
