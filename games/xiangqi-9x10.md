<!-- GENERATED from data/open/xiangqi-9x10.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Xiangqi (Chinese chess)

[Chess & chess variants](../families/chess.md) · [open problems](../pages/open-problems.md) · [data](../data/open/xiangqi-9x10.yaml)

<a id="open-xiangqi-9x10"></a>

## Open problem: Xiangqi (Chinese chess)

| | |
|---|---|
| Status | Partially solved (unverified) |
| Solved so far | selected endgames: 8,705 material combinations, up to 13 pieces, listed in a public online database (counted 2026-10-25); in 2026 Felicity EGTB 1.0 released downloadable tables for one attacking piece against none, one against one, and two against none |
| Next target | every ending up to a fixed piece count, as chess has through 7 pieces |
| Barrier | compute, memory: Material classes require the subgames reached by captures. Wu and Beal's 2002 paper gives a database size of 1,004,157,000 for one 10-piece ending: king, advisor, elephant, cannon and pawn against king, two advisors and two elephants. Their retrograde algorithm reduces memory use, but larger classes still require more positions to be indexed and evaluated. Repetition is not simply a draw: Felicity's README counts perpetual check and perpetual chase as losses, and the cloud database's documentation says its tables follow Asian rules. |
| Latest result | [Chinese Chess Cloud Database](https://www.chessdb.cn/egtb_info.html)\* |
| Last checked | 2026-12-28 |
| Record | [data/open/xiangqi-9x10.yaml](../data/open/xiangqi-9x10.yaml) |

**Unverified:** The database's inventory pages are undated and name no author; the 8,705 count is a row count of those pages on 2026-10-25, not repeated on 2026-12-28. Completion dates and independent correctness of the tables are not established, and no source says that any piece count is covered completely. Felicity's README says that its own verifier works for xiangqi, and its documentation says that all 666 one-against-one endings pass, by its own verifier. That is the author's check, not an independent one. The README and the December 2026 TalkChess post call the results exact, but the project's own documentation says 15 of the 666 are not proven exact at some positions: 2,224 starts of the perpetual-check search were left out, and the verifier cannot see a missing perpetual. For the two-against-none set with its smaller endings (1,134), one document says all are verified and another says 845 are (324 with one attacker, 521 with two). No source names the next target; it is this catalog's framing, by analogy with chess.

Searches for newer work:

- **2026-10-25** · Looked for: "xiangqi endgame tablebases seven eight pieces solved 2025", "Chinese chess tablebases complete 2026", and "象棋 残局库"; read both chessdb.cn inventories. Result: No published complete set of xiangqi endgame tables for any piece count, and no solution of the starting position. Felicity EGTB (restarted 2024) is a work in progress.
- **2026-12-28** · Looked for: a complete set of xiangqi tables for any piece count, or a solution of the starting position, by web search in English and Chinese, in OpenAlex for papers on Chinese chess endgame databases, and on the cloud database's front page, documentation, DTC inventory and part of its DTM inventory. Result: Felicity EGTB 1.0, now released with tables for three classes of xiangqi endings. No source claims every ending of a given piece count, and no solution of the starting position was found.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2002 | selected endgames in which one side has only defensive pieces, and their subgames | 378 databases counting all subgames, about 35 billion entries; they include the 10-piece ending of king, advisor, elephant, cannon and pawn against king, two advisors and two elephants, which the paper calls a theoretical win, provided the pawn has crossed or can safely cross the river and is not an 'old pawn' | — | Ren Wu and Donald F. Beal | [source](https://library.slmath.org/books/Book42/files/wu.pdf) |
| 2026-10-25 | public database of endgame tables | 8,705 material combinations listed, up to 13 pieces (counted on this date; the pages are undated) | — | Chinese Chess Cloud Database; its documentation says it integrates the endgame tables of the program Cyclone (象棋旋风) | [source](https://www.chessdb.cn/egtb_info.html) |
| 2026-12-10 | endings with one attacking piece (rook, cannon, horse or pawn) against none, one against one, and two against none, with advisors and elephants | 324, 666 and 810 endings, with distance to mate, released for download in Felicity EGTB 1.0; its documentation says all 666 one-against-one endings pass, by its own verifier, and that 15 of them are not proven exact at some positions | — | Nguyen Hong Pham | [source](https://talkchess.com/viewtopic.php?p=1000730) |

_Superseded rows stay in the table._

## Engines

- [Fairy-Stockfish](../engines/fairy-stockfish.md) (engine): competition result, [source](https://github.com/fairy-stockfish/Fairy-Stockfish/wiki/Tournament-results)
- [Pikafish](../engines/pikafish.md) (engine): rating, [source](https://www.pikafish.com/wiki/faq/vs-commercial-engines.html)

## References

- [Chinese Chess Cloud Database, DTC endgame-table inventory; undated, checked 2026-10-25](https://www.chessdb.cn/egtb_info.html)
- [Chinese Chess Cloud Database, DTM endgame-table inventory; undated](https://www.chessdb.cn/egtb_info_dtm.html)
- [Chinese Chess Cloud Database documentation: integrated Cyclone tables and Asian rules](https://www.chessdb.cn/cloudbook_info.html)
- [Ren Wu and Donald F. Beal, A Memory Efficient Retrograde Algorithm and Its Application To Chinese Chess Endgames, More Games of No Chance](https://library.slmath.org/books/Book42/files/wu.pdf) (2002)
- [Nguyen Hong Pham, Felicity EGTB README: the xiangqi sets and their rules](https://github.com/nguyenpham/FelicityEgtb)
- [Felicity EGTB docs, One attacker against one attacker: all 666 endings pass its own verifier, and 15 are not proven exact at some positions (section 7.2)](https://github.com/nguyenpham/FelicityEgtb/blob/5b6b637ddab23a6fcf5274ae340a6c06c059dbe4/docs/XqOneVsOneSizes.md)
- [Felicity EGTB docs, What's new in version 1.0: the three xiangqi sets, 'all verified'](https://github.com/nguyenpham/FelicityEgtb/blob/5b6b637ddab23a6fcf5274ae340a6c06c059dbe4/docs/WhatsNew.md)
- [Felicity EGTB docs, The xiangqi two-attacker set: 845 of its 1,134 endings generated and verified (section 2)](https://github.com/nguyenpham/FelicityEgtb/blob/5b6b637ddab23a6fcf5274ae340a6c06c059dbe4/docs/XqTwoAttackers.md)
- [phhnguyen, Why Felicity EGTB?, TalkChess: the three downloadable xiangqi sets](https://talkchess.com/viewtopic.php?p=1000730) (2026-12-10)
- [Xiangqi.com, How to Play Chinese Chess: board dimensions and pieces](https://www.xiangqi.com/how-to-play-xiangqi)

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Notes

Xiangqi, or Chinese chess, is played on the points of a board nine lines
wide and ten deep. Published retrograde analyses solve selected endgames by
working backward from wins and losses, using the smaller endings reached by
captures to evaluate larger ones.

Wu and Beal's 2002 work built 378 such databases. On 25 October 2026 the
Chinese Chess Cloud Database listed tables for 8,705 combinations of
material, from 3 to 13 pieces, most of them between 7 and 10. In December
2026 Felicity EGTB 1.0 released tables that can be downloaded, for endings
with one or two attacking pieces on the board. None of these is presented as
every ending of a given size, which chess has through seven pieces.
