<!-- GENERATED from data/games/bridg-it.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Bridg-It

[Connection games](../families/connection.md) · [all families](../README.md#families) · [data](../data/games/bridg-it.yaml)

*Also known as: Gale, Bridge-It.*

First player wins on the usual board at every size, and can start with any move

| | |
|---|---|
| Result | First player wins |
| Strength | Weak |
| Method | Mathematical proof |
| Year | 1961 |
| Solved by | Oliver Gross (pairing strategy, 1961); Alfred Lehman (general theorem, 1964) |
| Source | [Gross 1961; Lehman 1964](https://doi.org/10.1017/s0963548320000097) |
| Board | Two interlocking grids of dots, one per player; usually 6×5 or 7×6 dots each |
| Evidence | refereed |

## Rules solved

Each player owns one grid of dots. A turn joins two neighbouring dots of your own colour, and lines may not cross. The first player to connect their two sides of the board wins.

[Full rules as solved](https://arxiv.org/abs/1810.05190)

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 1961 | Usual board, every size | first player wins with a fixed pairing of moves | Weak | Oliver Gross | [source](https://arxiv.org/abs/1810.05190) |
| 1964-12 | Shannon switching game on any graph | the winner is known for every graph, with an explicit strategy | Weak | Alfred Lehman | [source](https://doi.org/10.1137/0112059) |
| 2020 | Usual board, every first move | first player wins after any first move | Weak | A. Nicholas Day and Victor Falgas-Ravry | [source](https://doi.org/10.1017/s0963548320000097) |

_Superseded rows stay in the table._

## References

- [A. Nicholas Day and Victor Falgas-Ravry, Maker–Breaker percolation games I: crossing grids (2020), §2.3: both strategies described, Lehman's proved in full](https://doi.org/10.1017/s0963548320000097)
- [The same paper, free copy](https://arxiv.org/abs/1810.05190)
- [Alfred Lehman, A Solution of the Shannon Switching Game, Journal of SIAM 12(4), 1964](https://doi.org/10.1137/0112059)
- [Shannon switching game, Wikipedia](https://en.wikipedia.org/wiki/Shannon_switching_game)

## Resources

**Write-ups**

- [Day and Falgas-Ravry, §2.3: a readable proof of the winning strategy](https://arxiv.org/abs/1810.05190)

## Notes

Bridg-It was invented by David Gale. A finished board always has exactly one
winner, so draws are impossible. An extra move never hurts, so the first
player must have a win; the strategies below say how to play it.

Gross's strategy pairs up the possible moves: whenever the opponent plays one
of a pair, the first player answers with the other.

Bridg-It is one case of the Shannon switching game. In that game two players
take turns on a network with two marked points. One claims links to join the
points; the other deletes links to separate them. When the player who joins
moves second, Lehman proved that they win exactly when some part of the
network containing both points holds two connected subnetworks that share no
links and each reach every point of that part. A deleted link in one can then
always be repaired from the other.

Day and Falgas-Ravry also cover stretched boards. If the first player's sides
are further apart than on the usual board, the second player wins by mirroring
each move.

The result, both strategies and their credit were checked in Day and
Falgas-Ravry. Lehman's paper itself is paywalled and was not read.
