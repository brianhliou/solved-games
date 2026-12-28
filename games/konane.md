<!-- GENERATED from data/open/konane.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Kōnane (8×7 and 8×8)

[Capture & board control](../families/capture.md) · [open problems](../pages/open-problems.md) · [data](../data/open/konane.yaml)

<a id="open-konane"></a>

## Open problem: Kōnane (8×7 and 8×8)

| | |
|---|---|
| Status | Smaller board solved |
| Solved so far | All boards up to 7×7 weakly solved, and every board with a side of 8 and the other side up to 6; all boards up to 6×6 strongly solved. On 8×7 the central opening loses for Black |
| Next target | 8×7: whether Black wins by opening in a corner, the one opening left |
| Barrier | compute: Runs on 8×7, 7×8 and 8×8 were stopped after 21 days without a result, while 7×7 took 1.28 hours on 64 threads and 6×6 took 6.6 seconds (Siefke 2025). Those runs were proof-number search. The thesis used retrograde analysis, a different method, only up to 6×6, where it met about 3.7 billion positions. |
| Latest result | [Siefke 2025](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) (2025-11-10) |
| Last checked | 2026-12-28 |
| Record | [data/open/konane.yaml](../data/open/konane.yaml) |

Searches for newer work:

- **2026-12-28** · Looked for: a solution of 8×7, 7×8 or 8×8 Kōnane, and any work after 2022 on the open 3×n and 4×n setups. Result: none; the newest work found is Siefke's thesis, which still calls the 3×n and 4×n results partial (p. 2).

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2020 | 4×9, 5×7, 6×6 and other boards | winner found by alpha-beta search; the thesis is not public, and this row follows Siefke's account of it (p. 1) | — | O. Kirk (bachelor's thesis, Maastricht University) | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |
| 2022-02-21 | narrow boards (1×n to 4×n) | 1×n and 2×n solved; 3×n solved except the horizontal corner setup; 4×n solved only for the vertical setup in the middle | — | Jos W. H. M. Uiterwijk | [source](https://api.crossref.org/works/10.3233/ICG-220198) |
| 2024 | 7×7 | solved, in 25.76 hours; the thesis is not public, and this row follows Siefke's account of it (pp. 1-2, 28) | — | Sheng-Yu Wu (master's thesis, National Taiwan Normal University) | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |
| 2025-11-10 | all boards up to 6×6 | complete endgame database | Strong | Benedikt Siefke | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |
| 2025-11-10 | all boards up to 7×7, and boards with a side of 8 and the other side up to 6 | Black (first player) wins 1×1, 1×5, 5×1, 5×5, 5×7, 7×5 and 7×7; White wins every other size (§4.4, Figure 4.3) | Weak | Benedikt Siefke | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |
| 2025-11-10 | 8×7, central opening | loses for Black; the two corner openings mirror each other and are unsolved (§4.4, §5.4) | — | Benedikt Siefke | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |
| 2025-11-10 | 8×7, 7×8 and 8×8 | winner unknown; runs stopped at the 21-day limit | — | Benedikt Siefke | [source](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) |

_Superseded rows stay in the table._

## References

- [Benedikt Siefke, "Solving Konane Using Proof-Number Search and Extensions", Bachelor's thesis, TU Berlin, 2025-11-10 (revised 2026-02-23). Weak solutions, winners by board size and the 8×7 opening: §4.4 (pp. 24-25) and §5.4 (pp. 28-29). Strong solutions up to 6×6: §4.5 (p. 25). Earlier solves by Kirk and Wu: pp. 1-2.](https://doc.neuro.tu-berlin.de/bachelor/2026-02-23-BA-BenediktSiefke.pdf) (2025-11-10)
- [Jos W. H. M. Uiterwijk, "Solving narrow Konane boards", ICGA Journal 43(3), pp. 162-183: publication record with abstract. 1×n and 2×n solved; 3×n solved except the horizontal corner setup; 4×n solved only for the vertical setup in the middle](https://api.crossref.org/works/10.3233/ICG-220198) (2022-02-21)
- [The same paper at the publisher (not opened for this entry; only the abstract was read)](https://journals.sagepub.com/doi/pdf/10.3233/ICG-220198) (2022-02-21)

## Notes

Black starts by removing a black stone from a corner or the centre, White removes a white stone next to the gap, and from then on every move is a capture by jumping. A player who cannot move loses. Board sizes are rows by columns, as in the thesis.
Siefke's thesis was read on 2026-12-28. Not read: Wu's and Kirk's theses, which Siefke says are not publicly accessible; the full text of Uiterwijk's paper; and Siefke's code repository. Siefke could not compare winners with either earlier thesis (§5.4), so the 7×7 winner given here rests on his run.
