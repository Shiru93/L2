# TP4 bis : sémaphores

> Miroir du **TP4** · résumé §5 · sur machine · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 4](../cours/cours04.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : banque
[banque.c](squelettes/banque.c) : deux threads font des virements en sens inverse. Le total devrait rester à 2000.

1. Exécute plusieurs fois. Pourquoi le total est-il faux ?
2. Corrige avec **un** sémaphore binaire, placé dans une structure locale à `main` (pas de globale).
3. Un étudiant utilise deux sémaphores, un par compte, et ne protège que l'opération sur chaque compte. Le total final est-il juste ? Que verrait un troisième thread qui afficherait sans cesse `a + b` ?
4. Un autre prend les **deux** verrous pour tout le virement, chacun en commençant par le compte débité. Que risque-t-il ?

## Exercice 2 : dialogue
Dans [dialogue.c](squelettes/dialogue.c), on veut `question 0 ?`, `réponse 0 !`, `question 1 ?`… Utilise un tableau de 2 sémaphores dans la pile de `main`. Les hésitations doivent pouvoir se faire en parallèle.

Quelles valeurs initiales ? Que se passe-t-il avec (1, 1) ? Avec (2, 0) ?

## Exercice 3 : chantier
| Tâche | Durée | Attend |
|---|---|---|
| plan | 1 | |
| murs | 3 | plan |
| jardin | 2 | plan |
| toit | 1 | murs |
| électricité | 2 | murs |
| peinture | 1 | électricité, toit |
| visite | 1 | peinture, jardin |

1. Graphe, durée séquentielle, durée minimale.
2. Parallélise [chantier.c](squelettes/chantier.c) avec le moins de threads possible. Vérifie avec `time`.
3. Lance-le 20 fois : l'ordre respecte-t-il toujours le tableau ?
