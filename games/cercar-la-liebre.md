<!-- GENERATED from data/games/cercar-la-liebre.yaml by `npm run build` (scripts/build-readme.ts). Edit the data, not this page. -->

# Cercar la liebre

[Hunt & unequal forces](../families/hunt.md) · [all families](../README.md#families) · [data](../data/games/cercar-la-liebre.yaml)

> **Not yet verified.** This record has not been checked against its primary source, so it is left out of the family tables and counts.

*Also known as: Catch the hare, Corner the hare, Juego de la liebre.*

The hunters win with perfect play. With 12 hunters this holds in all 18 rule variants the source leaves open, for every placement of the extra hunters and whichever side moves first (the source has the hare move first). With 11 or 10 hunters the hunters still win in every variant that lets hunters step backwards; without backward moves some starts are draws. The hare wins from the initial position in no variant.

| | |
|---|---|
| Result | Second player wins |
| Strength | Strong |
| Method | Retrograde analysis |
| Year | 2026 |
| Solved by | Victor Hasim Elexpe Ahamri |
| Source | [Elexpe Ahamri 2026](https://doi.org/10.5281/zenodo.25241831)\* |
| Board | 5x5 alquerque board (25 points). One hare, which cannot be captured, starts on the centre point c3; 12 hunters (the source also allows 11 or 10) start on ranks 1-2 with the extra hunters on rank 3. The hare moves first. |
| State space | 360,000,000 |
| Evidence | self-archived\* |

\* Self-archived: the result is available only from its authors (a repository, a post, a deposit), not yet refereed, formally verified or reproduced by someone else. The mark comes off when one of those happens. It applies to this repo's own results too.

## Solution history

| Date | Size or opening | Result | Strength | Credit | Source |
|---|---|---|---|---|---|
| 2026-12-15 | 12 hunters, all 18 rule variants, hare wins at 9 hunters left | hunters win in every variant and every placement of the extra hunters | Strong | Victor Hasim Elexpe Ahamri | [source](https://doi.org/10.5281/zenodo.25241831) |
| 2026-12-15 | 11 and 10 hunters | hunters win whenever hunters may step backwards; without backward moves some starts are draws | Strong | Victor Hasim Elexpe Ahamri | [source](https://doi.org/10.5281/zenodo.25241831) |

_Superseded rows stay in the table._

## References

- [V. H. Elexpe Ahamri — Cercar la liebre, the hunt game of Alfonso X's Libro de los juegos (1283), is a win for the hunters (Zenodo preprint, 2026). Strong solution of every rule variant by retrograde analysis, checked position by position by an independent second program (about 7.3 billion position values) and by mutation tests.](https://doi.org/10.5281/zenodo.25241831)
- [Alfonso X, Libro de los juegos (1283), Escorial MS T.I.6, fol. 91v — critical transcription and translation in S. Musser Golladay, Los libros de acedrex dados e tablas (PhD dissertation, University of Arizona, 2007), pp. 1372 and 625](http://fortuna.ludicum.org/HJT2k9/AlfonsoX.pdf)
- [Ludii Portal — Cercar La Liebre (rule sets 'Alfonso X', 'Murray' and 'Less Diagonal'; no solution)](https://ludii.games/details.php?keyword=Cercar%20La%20Liebre)

## Resources

**Code**

- [cercar-la-liebre-solved — solver (liebre.c), independent verifier (verificador.c), comparison and mutation scripts, and all result tables](https://github.com/victorelexpe/cercar-la-liebre-solved)

## Notes

Cercar la liebre ("corner the hare") is described on fol. 91v of Alfonso X's
Libro de los juegos (1283); Murray called it the earliest example of a hunt
game. One player has a single hare that cannot be captured; the other has 12,
11 or 10 hunters that must enclose it so it cannot move. The hare captures by
jumping over an adjacent hunter in a straight line and may take as many as it
can. Per the source, the hare wins once the hunters are reduced to nine.

The manuscript leaves several rules open: which diagonals the board has (all,
only the two long ones, none), whether hunters may step backwards, whether
multiple jumps are allowed (no, optional, compulsory once started), and where
the extra hunters stand. All combinations were solved: 18 variants, each about
360 million positions. The Ludii rule sets 'Alfonso X', 'Murray' and 'Less
Diagonal' are among them.

With nine hunters (letting play continue), the hunters win only 1.0% of
positions (674,492 of 65,375,200), all with the hare already nearly enclosed,
which bears out the source's claim that nine can never trap it.

The result is self-archived: a Zenodo preprint with public code, submitted to
the Board Game Studies Journal and not yet refereed.
