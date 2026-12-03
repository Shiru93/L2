# Système et Réseaux : cours, TD et TP « bis »

Les **mêmes notions** que tes TD et TP, avec de **nouveaux énoncés** : d'autres histoires, d'autres programmes, et d'autres angles (trouver le bug, prédire, partir de l'arbre pour écrire le code…).

| N° | Cours | TD (papier) | TP (machine) | Notions | Résumé |
|---|---|---|---|---|---|
| 0 | [cours](cours/cours00.md) | — | [sujet](tp00_bis/sujet.md) · [corrigé](tp00_bis/corrige.md) | Arguments, environnement, répertoires | §6 |
| 1 | [cours](cours/cours01.md) | [sujet](td01_bis/sujet.md) · [corrigé](td01_bis/corrige.md) | [sujet](tp01_bis/sujet.md) · [corrigé](tp01_bis/corrige.md) | fork, wait | §3 |
| 2 | [cours](cours/cours02.md) | [sujet](td02_bis/sujet.md) · [corrigé](td02_bis/corrige.md) | [sujet](tp02_bis/sujet.md) · [corrigé](tp02_bis/corrige.md) | exec, statuts, minishell | §3 |
| 3 | [cours](cours/cours03.md) | [sujet](td03_bis/sujet.md) · [corrigé](td03_bis/corrige.md) | [sujet](tp03_bis/sujet.md) · [corrigé](tp03_bis/corrige.md) | threads | §4 |
| 4 | [cours](cours/cours04.md) | [sujet](td04_bis/sujet.md) · [corrigé](td04_bis/corrige.md) | [sujet](tp04_bis/sujet.md) · [corrigé](tp04_bis/corrige.md) | sémaphores, dépendances | §5 |
| 5 | [cours](cours/cours05.md) | [sujet](td05_bis/sujet.md) · [corrigé](td05_bis/corrige.md) | [sujet](tp05_bis/sujet.md) · [corrigé](tp05_bis/corrige.md) | grands problèmes de synchronisation | §5 |
| 6 | [cours](cours/cours06.md) | [sujet](td06_bis/sujet.md) · [corrigé](td06_bis/corrige.md) | [sujet](tp06_bis/sujet.md) · [corrigé](tp06_bis/corrige.md) | read, write, tampons | §6 |
| 7 | [cours](cours/cours07.md) | [sujet](td07_bis/sujet.md) · [corrigé](td07_bis/corrige.md) | [sujet](tp07_bis/sujet.md) · [corrigé](tp07_bis/corrige.md) | tubes, dup2 | §7 |
| 8 | [cours](cours/cours08.md) | [sujet](td08_bis/sujet.md) · [corrigé](td08_bis/corrige.md) | [sujet](tp08_bis/sujet.md) · [corrigé](tp08_bis/corrige.md) | TD : bits et boutisme · TP : couche transport | §1, §8 |
| 9 | [cours](cours/cours09.md) | [sujet](td09_bis/sujet.md) · [corrigé](td09_bis/corrige.md) | [sujet](tp09_bis/sujet.md) · [corrigé](tp09_bis/corrige.md) | UDP, sérialisation | §8, §9 |
| 10 | [cours](cours/cours10.md) | [sujet](td10_bis/sujet.md) · [corrigé](td10_bis/corrige.md) | [sujet](tp10_bis/sujet.md) · [corrigé](tp10_bis/corrige.md) | protocoles TCP, poll | §9 |

Le [cours résumé](../cours/1_Cours_Systeme_Reseaux.md) et la [fiche méthodes](../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) sont à côté.

## Comment travailler

1. Lis le **cours** du même numéro, et réponds à ses questions.
2. Fais le **TD bis** sur papier, sans machine et sans corrigé. Reste au moins 10 minutes sur une question avant d'abandonner.
3. Fais le **TP bis** du même numéro.
4. Lis le corrigé, puis refais **le lendemain** ce que tu as raté, sans le relire.
5. Retourne au TD d'origine : il devrait te paraître plus facile.

## Compiler

`make` ici compile tous les corrigés, squelettes et exemples des cours ; `make clean` nettoie.

Tous les programmes des corrigés ont été compilés (gcc 12, `-Wall -Wvla`) et exécutés. Ceux à threads des n° 4, 5 et 10 ont été passés à ThreadSanitizer, sauf `td04_bis/ex1.c`. Les prototypes des fonctions sont à chercher dans `man` ou dans tes sujets de TP.

⚠️ Les extraits de code des sujets omettent les `#include` et certains tests. Dans les TP, tu dois les mettre.
