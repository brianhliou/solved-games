<!-- GENERATED from data/games/pylos.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Pylos

[Capture & board control](../families/capture.md) · [all families](../README.md#families) · [data](../data/games/pylos.yaml)

> **Not yet verified.** This record has not been checked against its primary source, so it is left out of the family tables and counts.

The second player wins under all three published rule sets.

| | |
|---|---|
| Result | Second player wins |
| Strength | Strong |
| Method | Retrograde analysis |
| Year | 2025 |
| Solved by | Yuki Sanno, Atsuya Yamamoto and Kunihito Hoki |
| Source | [Sanno et al. 2025](https://doi.org/10.1177/13896911261418683) |
| Board | 4×4 base for a four-level pyramid of 30 balls, 15 balls a side |
| State space | 12,000,000,000 |
| Distance to result | The first player loses within 36 moves under the children's rules, 40 under the standard rules and 46 under the rules for mature players. |
| Evidence | refereed |

## Rules solved

Players take turns placing a ball from their reserve on the 4×4 base or on top of any 2×2 square of balls. Raising a ball already on the board saves one from the reserve. The player who places the last ball, at the top, wins; a player who runs out of balls loses.

Rulings that could change the answer:

- Standard rules: completing a 2×2 square of your own colour lets you take back one or two of your balls.
- Children's rules: no balls are taken back for a square.
- Rules for mature players: a third set solved in the paper; its abstract does not spell out the difference.

[Full rules as solved](https://en.wikipedia.org/wiki/Pylos_(board_game))

## Variants

| Rules or board | Result | Strength | Source |
|---|---|---|---|
| Standard rules | Second player wins | Strong | [Yuki Sanno, Atsuya Yamamoto and Kunihito Hoki](https://doi.org/10.1177/13896911261418683) |
| Children's rules | Second player wins | Strong | [Yuki Sanno, Atsuya Yamamoto and Kunihito Hoki](https://doi.org/10.1177/13896911261418683) |
| Rules for mature players | Second player wins | Strong | [Yuki Sanno, Atsuya Yamamoto and Kunihito Hoki](https://doi.org/10.1177/13896911261418683) |

## References

- [Yuki Sanno, Atsuya Yamamoto & Kunihito Hoki, A Strongly Solving PYLOS Under Three Rule Sets, ICGA Journal, 2025](https://doi.org/10.1177/13896911261418683)

## Notes

Pylos was designed by David G. Royffe and is published by Gigamic.

The authors number the possible positions with a zero-suppressed binary
decision diagram, a compact way to store a very large set, and work
backwards from the finished games. They report that Pylos has a higher share
of zugzwang positions, where having to move is a disadvantage, than games
solved before it.

The result, the move counts and the position count come from the paper's
abstract. The full text is paywalled and was not read, so the entry is
unverified.
