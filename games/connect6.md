<!-- GENERATED from data/open/connect6.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Connect6 (19×19)

[Alignment & m,n,k games](../families/alignment.md) · [open problems](../pages/open-problems.md) · [data](../data/open/connect6.yaml)

<a id="open-connect6"></a>

## Open problem: Connect6 (19×19)

| | |
|---|---|
| Status | Partially solved (unverified) |
| Solved so far | 12 three-move openings solved in a 2010 paper and 12 openings in a 2013 paper, including Mickey Mouse, a win for Black; how far the two sets overlap is not stated |
| Next target | the value of the game from Black's first stone at the centre, covering every White reply |
| Barrier | branching, compute, algorithmic: Placing two stones per turn creates many candidate pairs. Relevance zones cut down the replies a proof has to search, but the published proofs cover selected openings. In 2010 Wu and Lin still could not solve tens of common openings, many of which experts believed to be well balanced, and wrote that whether 19×19 Connect6 will be solved is unknown. |
| Latest result | [Wu et al. 2013](https://ir.lib.nycu.edu.tw/handle/11536/21399/1/11536-21399-1.pdf) (2013-03) |
| Last checked | 2026-12-28 |
| Record | [data/open/connect6.yaml](../data/open/connect6.yaml) |

**Unverified:** The 2013 paper does not name the winner of each opening. The 2010 conference paper could not be opened, and is described here from the 2013 journal paper. No source names the next target; it is this list's own framing of what solving the game requires.

Searches for newer work:

- **2026-10-25** · Looked for: New opening proofs or a complete 19×19 solution after 2013. Searches included 'Connect6 solved openings 2024 2025 2026', 'Connect6 solved openings 2017 2020 2023', and later relevance-zone and opening-book research. Result: No newer extension of the 19×19 solved-opening set was verified. The 2016 7×7 paper could not be checked beyond its abstract. The 2021 paper evaluates an opening book through playing strength. The 2026 engine archive explicitly describes its current Connect6 findings as model predictions rather than solved-game proofs.
- **2026-12-28** · Looked for: opening proofs or a 19×19 solution after the 2013 paper, by web search and in OpenAlex for Connect6 papers since 2014. Result: none. By their abstracts, a 2015 paper on building opening books compares measures of move quality, and the 2016 paper's experiments are on 7×7 openings. The 2021 paper judges its opening book by win rate. The engine archive says its models suggest Black is likely winning, and that this is not a proof.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2010 | 19×19, 12 three-move openings among 65 positions solved | solved by relevance-zone-oriented proof (RZOP) search together with job-level proof-number search; ten of the 12 could not be solved by the simpler VCDT-for-null scheme, and six of those ten are shown as wins for Black, including Mickey Mouse and the straight opening | — | I-Chen Wu and Ping-Hung Lin | [source](https://ir.lib.nycu.edu.tw/handle/11536/32262/1/11536-32262-1.pdf) |
| 2010 | 19×19, 35 benchmark positions, ten of them three-move openings | solved by job-level proof-number search on a desktop grid, as described in the 2013 journal paper | — | I-Chen Wu, Hung-Hsuan Lin, Ping-Hung Lin, Der-Johng Sun, Yi-Chih Chan and Bo-Ting Chen | [source](https://ir.lib.nycu.edu.tw/handle/11536/21399/1/11536-21399-1.pdf) |
| 2013 | 19×19, 12 openings | ten three-move openings from the 35-position benchmark, and two more openings solved after the 2010 conference paper in about 7 and 35 hours on 16 cores | — | I-Chen Wu, Hung-Hsuan Lin, Der-Johng Sun, Kuo-Yuan Kao, Ping-Hung Lin, Yi-Chih Chan and Po-Ting Chen | [source](https://ir.lib.nycu.edu.tw/handle/11536/21399/1/11536-21399-1.pdf) |

_Superseded rows stay in the table._

## Engines

- [Cloudict](../engines/cloudict.md) (engine): competition result, [source](https://www.game-ai-forum.org/icga-tournaments/tournament.php?id=244)
- [Galvanise Zero (gzero)](../engines/galvanise-zero.md) (engine): competition result, [source](https://github.com/richemslie/galvanise_zero)
- [KataConnect6](../engines/kataconnect6.md) (engine): self-reported, [source](https://github.com/hzyhhzy/KataGomo/blob/master/README_old.md)

## References

- [I-Chen Wu, Hung-Hsuan Lin, Der-Johng Sun, Kuo-Yuan Kao, Ping-Hung Lin, Yi-Chih Chan and Po-Ting Chen, Job-Level Proof Number Search, IEEE Transactions on Computational Intelligence and AI in Games 5(1), 44–56 (2013); university repository copy](https://ir.lib.nycu.edu.tw/handle/11536/21399/1/11536-21399-1.pdf) (2013-03)
- [I-Chen Wu and Ping-Hung Lin, Relevance-Zone-Oriented Proof Search for Connect6, IEEE Transactions on Computational Intelligence and AI in Games 2(3), 191–207 (2010); university repository copy](https://ir.lib.nycu.edu.tw/handle/11536/32262/1/11536-32262-1.pdf) (2010-09)
- [I-Chen Wu et al., Job-Level Proof-Number Search for Connect6, Computers and Games 2010](https://www.researchgate.net/publication/220962568_Job-Level_Proof-Number_Search_for_Connect6) (2010)
- [Qiang Gao and Xinhe Xu, A solving strategy of connect6 based on K-in-a-row types (2016); 7×7 openings, abstract only](https://doi.org/10.1109/ccdc.2016.7531896) (2016)
- [Shao-Xiong Zheng, Wei-Yuan Hsu, Kuo-Chan Huang and I-Chen Wu, Connect6 Opening Leveraging AlphaZero and Job-Level Computing (2021); article page](https://www.jstage.jst.go.jp/article/pjsai/JSAI2021/0/JSAI2021_4N4IS1c05/_article/-char/en) (2021)
- [hzyhhzy, board-game AI archive: Connect6 model findings distinguished from proofs](https://hzyhhzy.github.io/boardgames/games.html)

## Notes

Connect6 is a six-in-a-row game: Black places one stone to start, then each player places two stones per turn. Relevance-zone search identifies where a defender must interfere with a threat; proof-number search combines the resulting cases, with jobs distributed to workers. In all but one of the papers' diagrams, a three-move opening is Black's first stone, White's two and Black's next two. Mickey Mouse and the straight opening are in both papers, so their counts cannot be added. The pages read do not call the solutions weak or strong, so no strength is given. Determining the value from the centre-stone start requires handling the remaining White replies.
