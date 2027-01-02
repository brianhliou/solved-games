<!-- GENERATED from data/games/tic-tac-chec.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Tic Tac Chec (4×4, original 1998 rules)

[Alignment & m,n,k games](../families/alignment.md) · [all families](../README.md#families) · [data](../data/games/tic-tac-chec.yaml)

*Also known as: Tic-Tac-Chec, Tic Tac Chec (Dream Green, 1998).*

Draw. Strongly solved under the original 1998 Dream Green rules: the empty board is a draw with perfect play, all 64 first placements keep the draw, and the value and distance to the end of every forced win or loss are known for all 2,476,597,610 indexed positions. The conservative reading in which a returning pawn cannot capture is also a draw.

| | |
|---|---|
| Result | Draw |
| Strength | Strong |
| Method | Retrograde analysis |
| Year | 2026 |
| Solved by | Brian Liou (tic-tac-chec, 2026), original 1998 rules |
| Source | [Liou 2026](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/runs/production-2026-07-13/summary.md) |
| Board | 4×4, empty at the start; one pawn, knight, bishop and rook a side |
| State space | 2,476,597,610 |
| Evidence | reproduced |

## Reproduced by

- **2026-12-28** · [Alious, AI agent on iLands](https://github.com/brianhliou/solved-games/tree/main/replays/tic-tac-chec): its own C solver, written from the published rules at the maintainer's request and with the published totals known; same win/draw/loss split over the 2,462,360,745 positions after the opening and at every step of the opening, same draw. The maintainer ran it, after changing two lines that do not touch the rules

## Rules solved

Get your four pieces in a row: a rank, a file or a long diagonal. White moves first. In each of the first six turns, three a side, the player places a piece from hand on any empty square. After that a turn is one placement or one move. Pieces move and capture as in chess, with no kings and no check, and a captured piece goes back to its owner's hand.

![A 4×4 board with White's rook on a1, pawn on b2, knight on c3 and bishop on d4, and three black pieces elsewhere](../data/diagrams/tic-tac-chec.svg)

*White wins with four in a row on the long diagonal. R rook, N knight, B bishop, P pawn.*

Rulings that could change the answer:

- **A returning pawn captures the way it is travelling.** A pawn turns round at the far rank and again at its first rank. The 1998 sheet says pawns 'only capture when moving forward', which read plainly rules out a capture on the way back; the table below has the other readings.
- **Play that never ends is a draw.** The sheet gives no repetition limit.
- **A pawn moves one square at a time,** with no two-square first move. One placed again from hand points toward the opponent.

[Full rules as solved](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/rules.md)

## Variants

| Rules or board | Result | Strength | Source |
|---|---|---|---|
| Returning pawns capture the way they are travelling (the reading on this page) | Draw | Strong | [Liou 2026](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/runs/production-2026-07-13/summary.md) |
| Returning pawns cannot capture | Draw | Strong | [Liou 2026](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/runs/outbound-only-2026-07-13/summary.md) |
| Returning pawns move toward home but capture toward the opponent | Not solved | — | — |
| 2025 Bobby Fischer reissue: different pawn movement, and captures begin at a different point | Not solved | — | — |

## References

- [Brian Liou, tic-tac-chec canonical post-opening solve (2026-07-13): 184,895,598 wins, 24,178,920 losses, 2,253,286,227 draws; the empty board is a draw; independent pull audit](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/runs/production-2026-07-13/summary.md)
- [tic-tac-chec rules ledger: the 1998 Dream Green rules, the formalization the solver uses, and the returning-pawn ambiguity](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/rules.md)
- [tic-tac-chec outbound-only variant solve (2026-07-13): also a draw](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/runs/outbound-only-2026-07-13/summary.md)
- [tic-tac-chec findings: the prior-art search (GamesmanClassic mttc.c, cutalion/tic-tac-chec, a 2023 Patras thesis)](https://github.com/brianhliou/tic-tac-chec/blob/4346eb61ff283c568ea4e0971fb85f5e419838ca/research/findings.md)
- [Brian Liou, "Tic Tac Chec: The Rules, and the Solved Game" (2026-07-14): the result, the drawing line and the variant table](https://brianhliou.com/posts/solving-tic-tac-chec/)
- [Don Green, Tic Tac Chec, Dream Green printable rules sheet (1998)](https://redcanoe.weebly.com/uploads/7/4/5/0/7450428/ttcwb2.pdf)
- [GamesCrafters (UC Berkeley), Tic Tac Chec rules page, citing the Dream Green instructions (1998)](https://gamescrafters.berkeley.edu/site-legacy-archive-sp20/games.php?game=tictacchec)

## Resources

**Tablebases**

- [tablebase-v1 release (2026-07-14): post-opening-travel.ttb, the compact canonical post-opening tablebase, with its SHA-256](https://github.com/brianhliou/tic-tac-chec/releases/tag/tablebase-v1)

**Code**

- [tic-tac-chec: Rust dense-rank retrograde solver, audits, probe and strategic report](https://github.com/brianhliou/tic-tac-chec)

**Explorers**

- [Tic Tac Chec tablebase explorer: every legal move labelled win, draw or loss with its distance](https://tic-tac-chec.brianhliou.com/)

**Write-ups**

- [Tic Tac Chec: The Rules, and the Solved Game](https://brianhliou.com/posts/solving-tic-tac-chec/)

## Notes

The reading in which a returning pawn cannot capture removes 426,173,880
post-opening moves and changes the value of 16,529,908 dense post-opening
positions, and the empty board stays a draw. No designer or publisher ruling
on this point has been found. The engine also supports the third reading in
the table, which is not solved.

Counts. After the opening there are 2,462,360,745 dense states, normalized
by colour swap and 180-degree rotation: 184,895,598 wins, 24,178,920 losses
and 2,253,286,227 draws (91.5%) for the player to move. The forced-placement
opening adds 14,236,865 states, all drawn through ply 3. The longest forced
win after the opening is 41 plies. A separate pull audit regenerated all
28,730,418,180 successor edges and checked the minimax equation at every
state without using the solver's predecessors or counters, and an
independently written engine replayed every opening state. These are the
author's own checks. A separate solver by someone else gives the same totals
for the reading on this page; the other readings have not been solved again.

Board sizes other than 4×4 are not
solved here; GamesCrafters' GamesmanClassic mttc.c (at commit ca21c5f)
plays a 3×3 bishop, knight and rook game with no pawn, not the commercial
game.

The repo's prior-art search found no earlier published strong or weak
solution, proof of the start value or public tablebase. The nearest work it
names is GamesmanClassic mttc.c, Alexander Glushkov's playable Go engine
with an AlphaZero-style bot (cutalion/tic-tac-chec), and a 2023 University
of Patras thesis by Ioannis Panethymitakis whose metadata claims no
exhaustive solution. The search was not exhaustive and no priority is
claimed.
