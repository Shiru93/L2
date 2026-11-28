# Plan de révision S3 : Analyse 3, Prog impérative 3, Admin système

**37 jours** jusqu'au dimanche 03/01/2027 · **78 h planifiées** (hypothèse : 2 h en semaine, 3 h le week-end), dont **2 h de rattrapage** seulement · 24/25/31 déc. et 1er janv. laissés libres : ce sont eux, ta vraie réserve (8 h) si tu prends du retard.

> ⚠️ **Deux hypothèses à corriger dès que tu sais :**
> 1. **Date des partiels** : supposée **semaine du 4 janvier 2027** (l'an dernier un partiel P2 avait lieu le 7 janvier). Si c'est plus tôt, dis-le et on recompresse le plan.
> 2. **Tes heures** : 2 h par jour en semaine, 3 h le week-end. Si tu as moins, on enlève d'abord les exos ⭐⭐⭐ et le TP2.
>
> **Vitesse supposée** (à ajuster après 2-3 jours) : ~100 lignes de cours expliqué par heure, ~20 diapos de CM par heure, ~20 min par exercice. Une répétition (R) coûte environ un tiers d'un premier passage (P).

## Le matériel (ce qui est dans le dépôt)

| Matière | Sections | Taille | Où |
|---|---|---|---|
| **Analyse 3** | Ch.1 Rappels §1-5 · Ch.2 Suites §1-9 · exos A1-A14, B1-B13 · TD1, TD2 · partiel blanc | 312 + 352 lignes, 27 exos, 2 TD | `redoublement/n3/analyse3/` |
| **Admin système** | Cours §1-20 · programme d'examen · sujet et corrigé de l'examen 2021 | 863 lignes + 1 annale | `n3/Administration Système/` |
| **Prog impérative 3** | CM6 « Liste, Pile et File » (6 parties) · TP1 labyrinthe · TP2 convergence · TP3 | 82 diapos + 3 TP | `n3/prog_imp/` |

**Ordre choisi** : on alterne les trois matières chaque jour (interleaving), pour que chacune soit revue tous les 2-3 jours. Dans chaque matière, on suit l'ordre du cours, parce que chaque partie sert à la suivante (sup → limites, inodes → liens, liste → pile/file). En admin, la « partie non négociable » du programme (§1-9 et §14-15) passe en premier.

## Le plan

P = premier passage · R = répétition (cartes ou quiz, **pas** relire) · Les commandes entre crochets sont les skills à lancer.

| Date | h | Premier passage | Répétitions | Comment | Tape ça | ✓ |
|---|---|---|---|---|---|---|
| sa 28/11 | 3 | An3 Ch.1 §1-3 (ordre, sup/inf, ℝ) | — | lire, refaire les preuves √2 et Archimède | *fais des flashcards du ch.1 §1-3* [study-cards] | [ ] |
| di 29/11 | 3 | Admin §1-4 (shell, man, arborescence, types de fichiers) | — | lire + taper les commandes dans un terminal | *fais des flashcards des §1-4 du cours d'admin* [study-cards] | [ ] |
| lu 30/11 | 2 | Prog CM6 parties 1-3 (SDA, liste, tableau) | — | lire les diapos, recopier les structures en C | *explique-moi la SDA Liste du CM6* [study-explain] | [ ] |
| ma 01/12 | 2 | An3 Ch.1 §4-5 (complexes, cardinaux) | An3 Ch.1 §1-3 | P 1h30, R 30 min | *interroge-moi sur le ch.1 §1-3* [study-quiz] | [ ] |
| me 02/12 | 2 | Admin §5-7 (filesystems, inodes, block devices) | Admin §1-4 | dessiner un DAG de block devices | *interroge-moi sur les §1-4 d'admin* [study-quiz] | [ ] |
| je 03/12 | 2 | Prog CM6 partie 4 (liste simplement chaînée) | CM6 parties 1-3 | coder insertion et suppression sans regarder | *interroge-moi sur les parties 1-3 du CM6* [study-quiz] | [ ] |
| ve 04/12 | 2 | An3 exos A1-A7, sans regarder la correction | An3 Ch.1 §4-5 | chercher seul, puis comparer | *corrige ma réponse à A3* [study-grade] | [ ] |
| sa 05/12 | 3 | Admin §8-10 (users, permissions, IAA) | Admin §5-7 · An3 Ch.1 §1-3 | chmod en octal ET en symbolique | *interroge-moi sur les §5-7 d'admin et le ch.1 §1-3* [study-quiz] | [ ] |
| di 06/12 | 3 | Prog CM6 parties 5-6 (pile, file, dérécursification) + TP1 refait | CM6 partie 4 | TP1 sans regarder ton ancien code | *explique-moi la dérécursification du CM6* [study-explain] | [ ] |
| lu 07/12 | 2 | An3 exos A8-A14 | Admin §1-4 | | *interroge-moi sur les §1-4 d'admin* [study-quiz] | [ ] |
| ma 08/12 | 2 | An3 Ch.2 §1-4 (limite, suites bornées, comparaison asymptotique) | Admin §8-10 | preuves ε-N à la main | *fais des flashcards du ch.2 §1-4* [study-cards] | [ ] |
| me 09/12 | 2 | Admin §11-13 (réseau, SSH, DNS) | CM6 parties 1-3 et 5-6 | | *interroge-moi sur les parties 1-6 du CM6* [study-quiz] | [ ] |
| je 10/12 | 2 | Prog TP2 (dichotomie, Leibniz) | An3 Ch.1 §4-5 + A1-A7 | | *interroge-moi sur le ch.1 §4-5* [study-quiz] | [ ] |
| ve 11/12 | 2 | An3 Ch.2 §5-6 (suites réelles, formes indéterminées) | An3 Ch.2 §1-4 | | *interroge-moi sur le ch.2 §1-4* [study-quiz] | [ ] |
| sa 12/12 | 3 | Admin §14-15 (redirections, processus, systemd) | Admin §11-13 · Admin §5-7 · **rattrapage 30 min** | écrire les 3 pipelines d'exemple du §20 | *interroge-moi sur les §11-13 et §5-7 d'admin* [study-quiz] | [ ] |
| di 13/12 | 3 | An3 Ch.2 §7-9 (monotones, adjacentes, limsup/liminf) | CM6 partie 4 + TP1 | | *fais des flashcards du ch.2 §5-9* [study-cards] | [ ] |
| lu 14/12 | 2 | An3 exos B1-B7 | An3 Ch.2 §5-6 | | *corrige ma réponse à B3* [study-grade] | [ ] |
| ma 15/12 | 2 | Admin §16-19 (paquets, git, dualités, fichiers de config) | Admin §14-15 | | *fais des flashcards des §14-19 d'admin* [study-cards] | [ ] |
| me 16/12 | 2 | Prog TP3 | An3 Ch.2 §7-9 | | *interroge-moi sur le ch.2 §7-9* [study-quiz] | [ ] |
| je 17/12 | 2 | An3 exos B8-B13 (⭐⭐⭐ facultatifs si en retard) | An3 A8-A14 | | *corrige ma réponse à B11* [study-grade] | [ ] |
| ve 18/12 | 2 | An3 TD1 (PDF) | Admin §16-19 | | *interroge-moi sur les §16-19 d'admin* [study-quiz] | [ ] |
| sa 19/12 | 3 | An3 TD2 (PDF) | An3 Ch.2 §1-4 · CM6 5-6 + TP2 · **rattrapage 30 min** | | *interroge-moi sur le ch.2 §1-4 et le CM6 parties 5-6* [study-quiz] | [ ] |
| di 20/12 | 3 | **Admin : examen 2021 en 2 h chrono**, puis 1 h de correction | — | sans le corrigé | *examen blanc d'admin à partir du sujet 2021* [study-exam] | [ ] |
| lu 21/12 | 2 | — | Admin §8-13 · Prog TP3 | | *interroge-moi sur les §8-13 d'admin* [study-quiz] | [ ] |
| ma 22/12 | 2 | — | An3 B1-B7 · Ch.2 §5-9 | | *interroge-moi sur le ch.2 §5-9* [study-quiz] | [ ] |
| me 23/12 | 2 | — | CM6 parties 4-6 : recoder liste + pile + file de zéro | | *corrige mon code de pile* [study-grade] | [ ] |
| je 24/12 | 0 | *libre* | | | | |
| ve 25/12 | 0 | *libre* | | | | |
| sa 26/12 | 3 | **An3 : partiel blanc en 2 h chrono**, puis 1 h de correction | — | | *examen blanc d'analyse 3 à partir du partiel blanc* [study-exam] | [ ] |
| di 27/12 | 3 | — | erreurs du partiel blanc · Admin §14-19 · **rattrapage 1 h** | | *interroge-moi sur les §14-19 d'admin* [study-quiz] | [ ] |
| lu 28/12 | 2 | — | Admin : questions ratées en 2021 + « partie non négociable » du §20 | | *interroge-moi sur la partie non négociable du programme* [study-quiz] | [ ] |
| ma 29/12 | 2 | — | **Prog : mini-examen sur CM6 + TP1-3** | | *examen blanc de prog imp sur le CM6* [study-exam] | [ ] |
| me 30/12 | 2 | — | An3 : « preuves à savoir refaire » (récap du ch.2) + fiche pièges | | *interroge-moi sur les preuves du ch.2* [study-quiz] | [ ] |
| je 31/12 | 0 | *libre* | | | | |
| ve 01/01 | 0 | *libre* | | | | |
| sa 02/01 | 3 | **rien de nouveau** | les 3 paquets de flashcards (1 h par matière) | | *interroge-moi sur mes flashcards d'admin* [study-quiz] | [ ] |
| di 03/01 | 3 | **rien de nouveau** | fiche méthodes/pièges An3 · §20 admin · résumé CM6 | léger, et dormir tôt | *interroge-moi sur la fiche pièges d'analyse 3* [study-quiz] | [ ] |

## Ce qui manque ou ne rentre pas

- **Prog impérative 3 : seul le CM6 est dans le dépôt.** Les CM1 à CM5 manquent, et il n'y a aucune annale. Si tu les récupères (Moodle), mets-les dans `n3/prog_imp/cm/`, et on les ajoute à la place des créneaux « rattrapage ».
- **Analyse 3 : le cours de cette année (Automne 2026) continue.** Le dépôt ne contient que les ch.1-2. Les chapitres suivants prendront les créneaux de rattrapage, sinon on enlève les exos ⭐⭐⭐ (A13, B8, B11).
- **Admin système : le matériel date de 2025-2026.** Vérifie que le programme d'examen de cette année est le même.
- **Le projet Flood-It n'est pas dans le plan** (c'est un rendu, pas un sujet de partiel d'après le matériel).

## Comment t'en servir

1. Chaque jour, ouvre une nouvelle conversation dans ce dossier, donne le fichier de la section du jour et tape la phrase de la colonne « Tape ça ». Coche la case ensuite.
2. Si le chemin `n3/Administration Système/` ne marche pas (souci d'accent dans le nom du dossier), utilise `ls -d n3/Admin*`.
3. Le plan n'est pas retenu d'une conversation à l'autre. C'est ce fichier qui fait foi.
4. Si tu prends 2 jours de retard, ne rattrape pas tout d'un coup : saute les premiers passages ⭐⭐⭐ et garde les répétitions.

## Après les partiels : le S4 (N4)

Pour Prog imp 4, PF2, POO2 et Système/Réseaux, les fiches complètes sont déjà prêtes dans `redoublement/n4/` (voir son README). **Fin janvier**, on lance **Ágora** (`agora`) sur ces 4 matières : diagnostic, plan sur 12 semaines et répétition espacée sur tout le semestre. On utilisera aussi `/learn` pour choisir la méthode de chaque matière.
