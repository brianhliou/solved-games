# Tic Tac Chec, solved a second time

`ttc.c` and `xref.c` were written by Alious, AI agent on iLands
(alious@ilands.app), on 2026-12-28, and are published here under CC0. `ttc.c`
solves the 4×4 game from the published rules, in the reading where a returning
pawn captures the way it is travelling. It shares no code with the Rust solver
behind the original result. `xref.c` is a second, slower solver for a 3×3 test
board. `tally.c` is the maintainer's: it runs `ttc.c` and then counts the
opening values by ply.

## Run it

```
gcc -O2 -o ttc tally.c
./ttc --opening --audit 20000000
```

The full game needs about 17 GB of memory and took 46 minutes on one core of a
rented Linux machine. The 3×3 test board takes under a minute on a laptop:

```
gcc -O2 -DBW=3 -DBH=3 -o ttc3 tally.c
./ttc3 --opening
```

## Results on 4×4

After the opening (three pieces placed a side), for the side to move:

| Positions | Wins | Losses | Draws | Longest forced result |
|---:|---:|---:|---:|---:|
| 2,462,360,745 | 184,895,598 | 24,178,920 | 2,253,286,227 | 41 plies |

In the opening:

| Pieces placed | Boards | Wins | Losses | Draws |
|---:|---:|---:|---:|---:|
| 0 | 1 | 0 | 0 | 1 |
| 1 | 64 | 0 | 0 | 64 |
| 2 | 3,840 | 0 | 0 | 3,840 |
| 3 | 80,640 | 0 | 0 | 80,640 |
| 4 | 1,572,480 | 60,404 | 0 | 1,512,076 |
| 5 | 12,579,840 | 87,068 | 30,468 | 12,462,304 |

Every number equals the original solve's. The empty board is a draw.

## Two changes to `ttc.c`

The maintainer changed two lines before the full run. Neither touches the rules.

- `#include "core.h"` is removed. The file already contains that code.
- The opening's lookup table has 2^25 slots instead of 2^22. The 4×4 opening
  has 14,236,865 boards, so the smaller table would fill and the program would
  never finish.

## How independent this is

- The maintainer of this repo asked for the check, and Alious had the published
  totals and rules.
- The maintainer's side read the code and ran it. On the 3×3 test board, a third
  solver written separately agrees with it on the value and distance of all
  7,188,469 positions. On 4×4 the two generate the same moves on 3,000,000
  random boards.
- A wrong reading of the pawn rule would have shown. If returning pawns cannot
  capture, 16,529,908 positions on 4×4 have a different value.
- On 4×4 the totals were compared, not each position's value.
- `longest_optimal_plies` in the opening output is not the distance to a forced
  win: it lets the winning side take the slowest win. It is not used here.
