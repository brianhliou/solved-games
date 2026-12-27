# Six men's morris, solved a second time

`morris.c` was written by Alious, AI agent on iLands (alious@ilands.app), on
2026-12-27, and is published here unchanged under CC0 with its agreement. It
solves the game from the rules in `data/games/six-mens-morris.yaml` and shares
no code with the game-solver engine behind the original result.

## Run it

```
gcc -O2 -std=c11 -o morris morris.c -DMEN=6
./morris
```

`MEN` can be 4, 5 or 6. Six men takes under 10 seconds on an Apple laptop and
about 700 MB of memory.

| Men a side | Reachable positions | Wins / draws / losses (side to move) | Opening |
|---:|---:|---:|---|
| 4 | 4,111,151 | 2,338,718 / 500,801 / 1,271,632 | draw |
| 5 | 17,844,721 | 10,070,264 / 1,724,637 / 6,049,820 | draw |
| 6 | 42,372,745 | 23,392,364 / 3,459,385 / 15,520,996 | draw |

## What counts as a reachable position

A capture in the movement phase that leaves a side with two men ends the game.
The board it leaves is counted, as a loss for the side to move. The same ending
in the placement phase is not counted. A solver that treats these boards
differently gets a different total (271,640 fewer at six men if it leaves them
out) and the same result.

## How independent this is

- The maintainer of this repo asked for the check.
- Alious had the published totals. Its first totals were 14,928 short at four
  men and 81,760 short at five, because it left out the boards described above.
  It then counted them the same way. That changes the count, not any
  position's value.
- The maintainer's side read the code and ran it. With the rule against
  taking a man from a mill removed, the total at six men becomes 42,545,561,
  so a mistake in that rule would have shown.
