<!-- GENERATED from data/open/international-draughts-10x10.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# International draughts (10×10)

[Capture & board control](../families/capture.md) · [open problems](../pages/open-problems.md) · [data](../data/open/international-draughts-10x10.yaml)

<a id="open-international-draughts-10x10"></a>

## Open problem: International draughts (10×10)

| | |
|---|---|
| Status | Partially solved (unverified) |
| Solved so far | endings with up to 7 pieces (2007) and 8-piece endings split 4–4 or 5–3 (2009), both by Ed Gilbert; in 2026 MichelG, on the World Draughts Forum, reports the endings with 1 to 8 pieces (the 8-piece table lists only two 6–2 splits and no 7–1), and exact values for about 92% of five men v four men and 45% of five men v five men, among positions where the side to move has no capture (not independently verified) |
| Next target | every ending of five men against five men, no kings; 44.9% of its non-capture positions have an exact value |
| Barrier | compute, storage: MichelG reported 171 GB for the partial five-men-a-side database in October 2026, and 1.192 TiB for all the databases together in November. Going on to 6 v 5 and perhaps 6 v 6 would, MichelG says, need a different indexing scheme and give lower percentages. Gilbert's 2009 4-versus-4 and 5-versus-3 build covered 16.5 trillion positions, used 365 GB for WLD data, and took 2.65 CPU years to build plus 2.91 CPU years to verify. These historical costs are not an estimate for completing the current target. |
| Latest result | [MichelG 2026](https://damforum.nl/viewtopic.php?p=149669) (2026-11-02)\* |
| Last checked | 2026-12-28 |
| Record | [data/open/international-draughts-10x10.yaml](../data/open/international-draughts-10x10.yaml) |

**Unverified:** The Dragon statistics pages say the results have not been independently verified, and a note there says they do not honour the 25-move rule. The 8-piece table lists every 4–4 and 5–3 split but only two 6–2 splits and no 7–1, although the announcement says 1 to 8 pieces. Gilbert's 2007 page says all positions with 2 to 7 pieces; the later database documentation limits each side to five pieces.

Searches for newer work:

- **2026-10-25** · Looked for: "international draughts 8 piece endgame database 9 pieces 2025", "Gilbert 9-piece draughts 2010", and "international draughts endgame database 2025 2026"; checked Kingsrow documentation and the Dragon author's October 2026 thread and statistics. Result: Found MichelG's 2026-10-19 partial 10-piece announcement and 2026-10-21 follow-up. No later completion, complete 9-piece database, or proof of the starting position's value was located. Kingsrow's September 2026 12-piece announcement concerns English checkers.
- **2026-12-28** · Looked for: later posts in MichelG's thread, other databases of 9 or more pieces, and a proof of the starting position, by web search, on the Kingsrow news page and in OpenAlex for international draughts papers since 2010. Result: MichelG's post of 2026-11-02, which raises the five-men-a-side coverage from 19% to 45%. Nothing later adds results. No complete 9-piece database and no proof of the starting position were found.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2007 | every ending with 2 to 7 pieces, and some 8- and 9-piece endings | Kingsrow databases completed; the 9-piece part includes five men v four men | — | Ed Gilbert | [source](https://edgilbert.org/InternationalDraughts/Culemborg2007.htm) |
| 2009-07-06 | 8-piece endings with 4 versus 4 or 5 versus 3 pieces | win, loss or draw for 16.5 trillion positions; also the distance to the next conversion move where it is at least 10 plies away | — | Ed Gilbert | [source](https://edgilbert.org/InternationalDraughts/8_piece_international_draughts_db.htm) |
| 2010 | distributed Kingsrow database, including a five-men-versus-four-men subset | version 1 distributed from 2010 to 2014; up to 8 pieces, at most five a side, plus this small 9-piece part | — | Ed Gilbert | [source](https://github.com/eygilbert/egdb_intl) |
| 2026-10-19 | endings with 1 to 8 pieces; part of five men v four men and five men v five men | 1–8-piece databases built in about 120 hours; exact values for 48.6% (5 v 4) and 18.9% (5 v 5) of non-capture positions; not independently verified | — | MichelG | [source](https://damforum.nl/viewtopic.php?t=8907) |
| 2026-11-02 | nine-piece endings, 5 v 4, with at most one king a side; five men v five men rebuilt from them | exact values for 92% of five men v four men and 45% of five men v five men, among positions where the side to move has no capture; not independently verified | — | MichelG | [source](https://damforum.nl/viewtopic.php?p=149669) |

_Superseded rows stay in the table._

## Engines

- [Dragon Draughts](../engines/dragon-draughts.md) (engine): competition result, [source](https://www.mdgsoftware.nl/draughts/tournament.html)
- [Kingsrow](../engines/kingsrow.md) (engine): competition result, [source](https://www.uwccpi2023.draughtsprograms.eu/conclusion.html)
- [Scan](../engines/scan.md) (engine): competition result, [source](https://hjetten.home.xs4all.nl/scan/scan.html)

## References

- [MichelG, 10 piece endgame databases, World Draughts Forum: post of 2 November 2026](https://damforum.nl/viewtopic.php?p=149669) (2026-11-02)
- [The same thread, opening post: endings with 1 to 8 pieces and the first partial 9- and 10-piece databases](https://damforum.nl/viewtopic.php?t=8907) (2026-10-19)
- [Dragon database statistics: index of the full and partial tables](https://www.mdgsoftware.nl/draughts/stats/index.html)
- [Dragon partial 5050 database statistics (five men v five men)](https://www.mdgsoftware.nl/draughts/stats/partial-details-5050.html)
- [Dragon partial 5040 database statistics (five men v four men)](https://www.mdgsoftware.nl/draughts/stats/partial-details-5040.html)
- [Ed Gilbert, Kingsrow International: Culemborg 2007 and endgame databases](https://edgilbert.org/InternationalDraughts/Culemborg2007.htm) (2007-12-05)
- [Ed Gilbert, 8 Piece International Draughts Database](https://edgilbert.org/InternationalDraughts/8_piece_international_draughts_db.htm) (2009-07-06)
- [Ed Gilbert, egdb_intl: database coverage and distribution history](https://github.com/eygilbert/egdb_intl)
- [Ed Gilbert, Kingsrow news: September 2026 English-checkers announcement](https://edgilbert.org/Checkers/KingsRow.htm)
- [MDG Software, About page of the site that hosts the Dragon statistics](https://www.mdgsoftware.nl/about.html)

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Notes

International draughts is played on a 10×10 board with twenty pieces per
side. Men can capture backward as well as forward, and kings can travel
along a diagonal. Its endgame results concern a different ruleset from
English checkers.

Endgame databases assign values by working backward through smaller
endings. Gilbert's 2009 page covers the four-versus-four and
five-versus-three splits of eight pieces; the Kingsrow news page calls the
same work a full 8-piece database.

In October 2026 MichelG reported on the World Draughts Forum the endings with
1 to 8 pieces, built on a single 24-core machine, then partial tables for five men against four
and five men against five. The post says they were generated "for fun"; they
are too large to distribute. The partial tables hold exact wins, draws and
losses where these could be settled. In November, after adding the 5 v 4
endings with at most one king a side, MichelG rebuilt the five-men-a-side
table: exact values rose from 18.9% to 44.9% of the positions where the player
to move has no capture, and stand at 82.3% when capture positions are counted.
The statistics index shows this table as five men against five men, and lists
no ten-piece ending with kings. MichelG says the databases came from a
slightly adapted version of the Dragon program's endgame generator. None of this proves the value of the starting position.
