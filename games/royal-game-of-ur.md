<!-- GENERATED from data/games/royal-game-of-ur.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Royal Game of Ur

[Games of chance](../families/chance.md) · [all families](../README.md#families) · [data](../data/games/royal-game-of-ur.yaml)

*Also known as: Game of Twenty Squares.*

The first player wins 51.54% of games under the Finkel rules when both sides play perfectly, 50.41% under Blitz and 50.48% under Masters. The game uses dice, so this is an edge in the odds and not a forced win.

| | |
|---|---|
| Result | First player wins |
| Strength | Strong |
| Method | Value Iteration |
| Year | 2025 |
| Solved by | Padraig X. Lamont and Jeroen Olieslagers |
| Source | [Olieslagers & Lamont 2026](https://doi.org/10.1177/13896911261501817) |
| Board | 20 squares, seven pieces a side, four tetrahedral dice (Finkel rules) |
| State space | 275,827,872 |
| Evidence | refereed |

## Rules solved

Each player races seven pieces along a path that is partly shared. The dice say how far one piece moves. Landing on an opponent's piece sends it back to the start, and landing on a rosette gives another roll. The first player to bear off all seven pieces wins.

Rulings that could change the answer:

- Finkel rules: a piece on a rosette cannot be captured, and an exact roll is needed to bear off.
- The Blitz and Masters rule sets differ from Finkel; each was solved separately.

[Full rules as solved](https://royalur.net/rules)

## Variants

| Rules or board | Result | Strength | Source |
|---|---|---|---|
| Finkel | First player wins | Strong | [Padraig X. Lamont and Jeroen Olieslagers](https://doi.org/10.1177/13896911261501817) |
| Blitz | First player wins | Strong | [Padraig X. Lamont and Jeroen Olieslagers](https://doi.org/10.1177/13896911261501817) |
| Masters | First player wins | Strong | [Padraig X. Lamont and Jeroen Olieslagers](https://doi.org/10.1177/13896911261501817) |

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2025-03-10 | Finkel, Blitz and Masters rules | optimal move and winning chance computed for every position | Strong | Padraig X. Lamont and Jeroen Olieslagers | [source](https://royalur.net/solved) |
| 2026-10-30 | Finkel, Blitz and Masters rules | refereed paper: the first player wins 51.54%, 50.41% and 50.48% | Strong | Jeroen Olieslagers and Padraig X. Lamont | [source](https://doi.org/10.1177/13896911261501817) |

_Superseded rows stay in the table._

## References

- [Jeroen Olieslagers & Padraig X. Lamont, Strongly Solving the Royal Game of Ur, ICGA Journal, 2026](https://doi.org/10.1177/13896911261501817)
- [Padraig Lamont, How we solved the Royal Game of Ur, RoyalUr.net, 10 March 2025: method and state counts](https://royalur.net/solved)

## Resources

**Tablebases**

- [RoyalUr models on Hugging Face: the solved win chances for each rule set](https://huggingface.co/sothatsit/RoyalUrModels)

**Code**

- [royalur-java: trains and reads the solved models](https://github.com/RosetteGames/royalur-java)
- [game_of_ur: Jeroen Olieslagers' solver in Julia](https://github.com/JeroenOlieslagers/game_of_ur)

## Notes

The original rules are not known. The Finkel rules are a modern
reconstruction by Irving Finkel of the British Museum, for the boards that
Leonard Woolley excavated at Ur in the 1920s.

Because of the dice, no player can force a win. "Strongly solved" here means
that the best move and the exact chance of winning are known for every
position. The first-player result records which side has the better odds at
the start.

Pieces can be sent back, so positions can repeat, and the authors solve the
game by value iteration. Scored pieces never return, which splits the game
into smaller parts that are solved in order.

The percentages come from the paper's abstract; the full text is paywalled
and was not read. The method and state counts come from the authors' own
write-up.
