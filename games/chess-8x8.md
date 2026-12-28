<!-- GENERATED from data/open/chess-8x8.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Chess (8×8)

[Chess & chess variants](../families/chess.md) · [open problems](../pages/open-problems.md) · [data](../data/open/chess-8x8.yaml)

<a id="open-chess-8x8"></a>

## Open problem: Chess (8×8)

| | |
|---|---|
| Status | Partially solved (unverified) |
| Solved so far | every position with up to 7 pieces, castling rights excluded (2018); 8-piece endings with a pair of opposing pawns on one file (op1, published 2026); about 15% of the pawnless 8-piece endings (2021) |
| Next target | Complete 8-piece win/draw/loss and DTZ50 tables, without castling rights |
| Barrier | compute, storage, memory: Ronald de Man's tb8gen documentation estimates 1,500–2,000 TB for a complete compressed 8-piece WDL/DTZ set. It says one 8-piece table will probably take "many weeks, if not months" to generate, with 64 or 128 GB of RAM for a pawnless table and 32 GB for one with a single pawn. The generator does not yet support tables with more than one pawn. These are estimates for this implementation; his KQQQvKQQQ table took 6 hours to generate. |
| Latest result | [Bourzutschky & Fiekas 2026](https://github.com/lichess-org/op1) (2026)\* |
| Last checked | 2026-12-28 |
| Record | [data/open/chess-8x8.yaml](../data/open/chess-8x8.yaml) |

**Unverified:** The June 2026 KQQQvKQQQ announcement reports agreement with Bourzutschky's counts, but says the new WDL/DTZ verification code had not yet been run on that table; no later verification report was found in the thread. The two Lichess blog posts could not be opened (403). The coverage of op1 rests on its repository's README, its release date on a TalkChess post of the same day, and the 2018 completion on TalkChess posts. The README names Marc Bourzutschky only; Niklas Fiekas's part comes from search-indexed text of the Lichess post. The Lomonosov site did not respond on 2026-12-28.

Searches for newer work:

- **2026-10-25** · Looked for: "chess seven man eight man tablebases 2025 2026 Lomonosov Syzygy", "8-piece tablebases 2026 complete", and "chess tablebases complete October 2026"; checked the Lichess release, tb8gen documentation and subsequent TalkChess discussion. Result: Found the February 2026 op1 release and de Man's June 2026 KQQQvKQQQ result. No newer published complete 8-piece set or proof of the standard starting position's value was located.
- **2026-12-28** · Looked for: a complete 8-piece set, new 8-piece tables since June 2026, or a proof of the starting position's value, by web search, in OpenAlex for 2026 and to the end of the TalkChess generator thread. Result: none. The thread's last post is from 18 September 2026 and reports no new 8-piece tables.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2012 | 7-piece endings with 4 pieces against 3 (525 tables) and 5 against 2 (350 tables) | tables computed on Moscow State University's Lomonosov supercomputer, which for a won position show the line with the fewest moves; 6 pieces against a lone king left out | — | Zakharov and Makhnichev, as Chessdom names them; release announced in March 2013, which fits the 2012 in ChessBase (2022) and not the 2021 it also gives | [source](https://www.chessdom.com/7-men-tablebases/) |
| 2018-08 | all endgames through 7 pieces, without castling rights | Syzygy WDL/DTZ tables completed for every 7-piece ending | Strong | Bojun Guo (computation) and Ronald de Man (tablebase code) | [source](https://talkchess.com/viewtopic.php?p=771869) |
| 2021-04-12 | about 15% of the pawnless 8-piece endings | one-sided distance-to-conversion tables; castling and the 50-move rule excluded | — | Marc Bourzutschky | [source](https://www.arves.org/arves/index.php/en/endgamestudies/theory/1509-8-men-tablebase-first-explorations) |
| 2021 | 8-piece endings with one pawn a side, facing each other on the same file | distance-to-conversion results; longest win found takes at least 584 moves to mate or to a won 7-piece ending, in king, rook, two bishops and pawn against king, queen and pawn. The number of endings computed is not stated | — | Marc Bourzutschky; the article is undated, and its latest games are from August 2021 | [source](https://www.arves.org/arves/index.php/en/endgamestudies/theory/1533-8-men-tablebase-explorations-opposing-1-pawn-endgames) |
| 2026-02-07 | 8-piece endings with at least one pair of opposing pawns on the same file (op1) | distance-to-conversion tables published and probeable on Lichess | — | Marc Bourzutschky and Niklas Fiekas, with Lichess | [source](https://github.com/lichess-org/op1) |
| 2026-06-20 | 8-piece KQQQvKQQQ | WDL/DTZ tables generated; counts reported to agree with Bourzutschky | — | Ronald de Man | [source](https://talkchess.com/viewtopic.php?start=30&t=86313) |

_Superseded rows stay in the table._

## Engines

- [Fairy-Stockfish](../engines/fairy-stockfish.md) (engine): competition result, [source](https://github.com/fairy-stockfish/Fairy-Stockfish/wiki/Tournament-results)
- [Fathom](../engines/fathom.md) (solver): perfect play, [source](https://github.com/jdart1/Fathom#readme)
- [Stockfish](../engines/stockfish.md) (engine): competition result, [source](https://www.chessdom.com/stockfish-claims-its-19th-tcec-title-defeating-reckless-in-the-superfinal/)

## References

- [Lichess, op1: Marc Bourzutschky's partial 8-piece tablebase (every 8-piece ending with at least one pair of opposing pawns on the same file)](https://github.com/lichess-org/op1) (2026)
- [Ronald de Man, KQQQvKQQQ result, disk-based 8-piece TB generator thread](https://talkchess.com/viewtopic.php?start=30&t=86313) (2026-06-20)
- [Lichess, Op1 - Partial 8-piece tablebase available](https://lichess.org/@/lichess/blog/op1-partial-8-piece-tablebase-available/1ptPBDpC) (2026-02-07)
- [Lichess, 7-piece Syzygy tablebases are complete](https://lichess.org/@/lichess/blog/7-piece-syzygy-tablebases-are-complete/W3WeMyQA) (2018-08-19)
- [TalkChess, BIG NEWS! The 7 man syzygy tablebase files are complete (Dann Corbit, opening post)](https://talkchess.com/viewtopic.php?p=771869) (2018-08-20)
- [TalkChess, Tablebase suggestion thread: op1 announced on 7 February 2026; Ronald de Man on the 7-piece set and the 8-piece generator](https://talkchess.com/viewtopic.php?p=989392) (2026-02)
- [Marc Bourzutschky, 8-men Tablebase explorations: opposing 1-pawn endgames](https://www.arves.org/arves/index.php/en/endgamestudies/theory/1533-8-men-tablebase-explorations-opposing-1-pawn-endgames) (2021)
- [Marc Bourzutschky, 8-men Tablebase: first explorations](https://www.arves.org/arves/index.php/en/endgamestudies/theory/1509-8-men-tablebase-first-explorations) (2021)
- [Ronald de Man, tb8gen documentation and resource estimates](https://github.com/syzygy1/tb8gen/blob/master/README.md)
- [Niklas Fiekas, python-chess Syzygy probing documentation](https://python-chess.readthedocs.io/en/latest/syzygy.html)
- [Chessdom, 7-men tablebases: the Lomonosov set covers 4 against 3 and 5 against 2, and leaves out 6 against a lone king](https://www.chessdom.com/7-men-tablebases/) (2013-03-31)
- [ChessBase, 8-piece endgame tablebases: first findings and interview (says the Lomonosov set came out in 2012, and in another sentence that the supercomputer helped calculate the full set in 2021)](https://en.chessbase.com/post/8-piece-endgame-tablebases-first-findings-and-interview) (2022-05-11)
- [Lomonosov tablebase publisher, About Lomonosov tablebases](https://tb7.chessok.com/about-site)

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Notes

Standard chess is played on an 8×8 board. Endgame tablebases work backward
from terminal positions, assigning exact values to the positions they cover.
Piece counts include both kings. Complete seven-piece coverage excludes
castling rights; Syzygy supports play under the 50-move rule.

The op1 extension covers eight-piece positions with opposing white and
black pawns on the same file. Neither
pawn can promote before a capture, so this subset can be built from known
smaller endings. Lichess says the subset accounts for more than half of
the eight-piece positions reached in practical play there. Its DTC results
ignore the 50-move rule.

A ChessBase article of May 2022 says Bourzutschky shared findings on all the
pawnless eight-piece endings and gives 584 moves as their longest win. The
584-move position has a pawn on each side, and in his own article the count is
at least 584 moves to mate or to a won 7-piece ending. His own 2021 note says
about 15% of the pawnless endings, so this entry follows his note.

Full eight-piece coverage must account for captures and every possible
promotion, including underpromotions. Endgame solutions do not establish
the value of the standard starting position.
