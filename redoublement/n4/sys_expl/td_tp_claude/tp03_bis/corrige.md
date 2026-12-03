# TP3 bis : corrigé

1. [extremes.c](corrige/extremes.c) (min 0, max 91).
2. [lettres.c](corrige/lettres.c). Version 2 : les comptes sont **trop petits** et changent à chaque exécution. Version 3 : juste, mais en général plus lente que la version séquentielle, car les threads passent leur temps à s'attendre. Version 4 : juste et rapide, puisqu'il n'y a plus rien de partagé pendant le calcul.

   Bornes : `d * N / K` et `(d + 1) * N / K`. Le dernier bloc finit exactement à N.
3. [premiers.c](corrige/premiers.c) (412 849 premiers). Mesures sur ta machine (16 CPU, K = 4) :

| Version | Temps réel | Durée des threads |
|---|---|---|
| séquentielle | 1,24 s | |
| blocs (`-DBLOCS`) | 0,44 s | 0,19 / 0,31 / 0,38 / 0,44 |
| paquets de 1000 | 0,32 s | 0,32 chacun |

   Tester un grand nombre coûte plus cher : le dernier bloc est le plus long. Un par un avec K = 4, les threads 0 et 2 ne reçoivent que des **pairs**, éliminés immédiatement.
