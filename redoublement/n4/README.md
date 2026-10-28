# Révisions N4 : Prog impérative 4, Prog fonctionnelle 2, POO2, Système et Réseaux

Fiches construites à partir de **tout** le contenu de `n4/` (CM, TD, TP, TP notés, partiels 2026 et leurs corrigés).
Tout le code a été **vérifié sur machine** :
- **C** : gcc + AddressSanitizer, avec la bibliothèque du TP4 ;
- **Rocq/Coq** : coqc 8.16 + ssreflect ;
- **OCaml** : l'interpréteur ;
- **Java** : javac + exécution.

## Organisation (même structure que `n3/analyse3`)

| Matière | 1. Cours expliqué | 2. Fiche méthodes et pièges | 3. Exercices corrigés | 4. Partiel blanc + corrigé |
|---|---|---|---|---|
| **Prog impérative 4** (C, arbres) | [cours](prog_imp4/cours/1_Cours_Prog4.md) | [fiche](prog_imp4/fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) | [TD1-6, TP noté, partiel 2026](prog_imp4/exo_claude/3_Exercices_corriges.md) | [partiel blanc](prog_imp4/partiel_claude/4_Partiel_blanc.md) |
| **Prog fonctionnelle 2** (OCaml, Rocq) | [cours](prog_fonc_2/cours/1_Cours_PF2.md) | [fiche](prog_fonc_2/fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) | [TD1-11](prog_fonc_2/exo_claude/3_Exercices_corriges.md) | [partiel blanc](prog_fonc_2/partiel_claude/4_Partiel_blanc.md) |
| **POO2** (design patterns Java) | [cours](poo2/cours/1_Cours_POO2.md) | [fiche](poo2/fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) | [TD1-6](poo2/exo_claude/3_Exercices_corriges.md) | [partiel blanc](poo2/partiel_claude/4_Partiel_blanc.md) |
| **Système et Réseaux** (processus, threads, tubes, sockets) | [cours](sys_expl/cours/1_Cours_Systeme_Reseaux.md) | [fiche](sys_expl/fiche_methodes_claude/2_Fiche_Methodes_Pieges.md) | [TD, TP, partiels 2026](sys_expl/exo_claude/3_Exercices_corriges.md) | [partiel blanc](sys_expl/partiel_claude/4_Partiel_blanc.md) |

## Comment s'en servir

1. **Pendant le semestre**, chaque semaine : lire la section du **cours** qui correspond au CM, **avant** le TD. Ensuite, faire le TD **sans regarder**, puis comparer avec les **exercices corrigés**.
2. **Deux semaines avant un partiel** : refaire les **vrais partiels 2026** (dans `n4/…/partiels/`) **en temps limité**, puis le **partiel blanc**.
3. **La veille et le matin** : uniquement la **fiche méthodes et pièges**.

## Ce qui rapporte le plus de points (d'après les partiels 2026)

- **Prog4** : la définition d'un **ABR** et ses fonctions (recherche, suppression, fusion, test ABR avec bornes) font **la moitié** du barème. Il faut aussi savoir **simuler un tas** et **une insertion dans un LLRBT** (6 opérations à lister). ⚠️ Lis la « priorité au plus GRAND / PETIT » de **chaque** exercice.
- **PF2** : **l'exercice 1 de logique (12 pts)** revient à chaque fois, sous la même forme : un terme `exact`, des tactiques, un arbre. Ensuite viennent les **preuves papier très détaillées** par induction (chaque `=` justifié) et les **prédicats inductifs**.
- **Système et Réseaux** : chaque partiel contient un exercice **threads + sémaphores** (graphe de dépendances, ou problème « avec une histoire » comme le cuisinier ou le coiffeur), un exercice **fork / exec / tubes / dup2**, et au P2 un gros exercice **sockets TCP** (lecture d'un flux selon le protocole, `poll`, `getaddrinfo`). Les arbres de `fork` et les comptages d'affichages reviennent aussi.
- **POO2** : écrire un **Decorator** (itérateur ou collection) et un **Builder** propres, avec les **bonnes exceptions**. Savoir justifier le choix d'un pattern avec les 3 principes.
