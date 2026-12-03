# Système et Réseaux : TD et TP « bis »

Les **mêmes notions** que tes TD et TP, avec de **nouveaux énoncés** : d'autres histoires, d'autres programmes, et d'autres angles (trouver le bug, prédire, partir de l'arbre pour écrire le code…).

| N° | TD (papier) | TP (machine) | Notions | Cours |
|---|---|---|---|---|
| 0 | — | [sujet](tp00_bis/sujet.md) · [corrigé](tp00_bis/corrige.md) | Arguments, environnement, répertoires | §6 |
| 1 | [sujet](td01_bis/sujet.md) · [corrigé](td01_bis/corrige.md) | [sujet](tp01_bis/sujet.md) · [corrigé](tp01_bis/corrige.md) | fork, wait | §3 |
| 2 | [sujet](td02_bis/sujet.md) · [corrigé](td02_bis/corrige.md) | [sujet](tp02_bis/sujet.md) · [corrigé](tp02_bis/corrige.md) | exec, statuts, minishell | §3 |
| 3 | [sujet](td03_bis/sujet.md) · [corrigé](td03_bis/corrige.md) | [sujet](tp03_bis/sujet.md) · [corrigé](tp03_bis/corrige.md) | threads | §4 |
| 4 | [sujet](td04_bis/sujet.md) · [corrigé](td04_bis/corrige.md) | [sujet](tp04_bis/sujet.md) · [corrigé](tp04_bis/corrige.md) | sémaphores, dépendances | §5 |
| 5 | [sujet](td05_bis/sujet.md) · [corrigé](td05_bis/corrige.md) | [sujet](tp05_bis/sujet.md) · [corrigé](tp05_bis/corrige.md) | grands problèmes de synchronisation | §5 |
| 6 | [sujet](td06_bis/sujet.md) · [corrigé](td06_bis/corrige.md) | [sujet](tp06_bis/sujet.md) · [corrigé](tp06_bis/corrige.md) | read, write, tampons | §6 |
| 7 | [sujet](td07_bis/sujet.md) · [corrigé](td07_bis/corrige.md) | [sujet](tp07_bis/sujet.md) · [corrigé](tp07_bis/corrige.md) | tubes, dup2 | §7 |
| 8 | [sujet](td08_bis/sujet.md) · [corrigé](td08_bis/corrige.md) | [sujet](tp08_bis/sujet.md) · [corrigé](tp08_bis/corrige.md) | TD : bits et boutisme · TP : couche transport | §1, §8 |
| 9 | [sujet](td09_bis/sujet.md) · [corrigé](td09_bis/corrige.md) | [sujet](tp09_bis/sujet.md) · [corrigé](tp09_bis/corrige.md) | UDP, sérialisation | §8, §9 |
| 10 | [sujet](td10_bis/sujet.md) · [corrigé](td10_bis/corrige.md) | [sujet](tp10_bis/sujet.md) · [corrigé](tp10_bis/corrige.md) | protocoles TCP, poll | §9 |

Le [cours](../cours/1_Cours_Systeme_Reseaux.md) et la [fiche méthodes](../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) sont à côté.

## Comment travailler

1. Fais le **TD bis** sur papier, sans machine et sans corrigé. Reste au moins 10 minutes sur une question avant d'abandonner.
2. Fais le **TP bis** du même numéro.
3. Lis le corrigé, puis refais **le lendemain** ce que tu as raté, sans le relire.
4. Retourne au TD d'origine : il devrait te paraître plus facile.

## Compiler

`make` ici compile tous les corrigés et squelettes ; `make clean` nettoie.

Tous les programmes des corrigés ont été compilés (gcc 12, `-Wall -Wvla`) et exécutés. Ceux à threads des n° 4, 5 et 10 ont été passés à ThreadSanitizer, sauf `td04_bis/ex1.c`. Les prototypes des fonctions sont à chercher dans `man` ou dans tes sujets de TP.

⚠️ Les extraits de code des sujets omettent les `#include` et certains tests. Dans les TP, tu dois les mettre.
