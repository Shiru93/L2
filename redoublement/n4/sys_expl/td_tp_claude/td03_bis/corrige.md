# TD3 bis : corrigé

## Ex. 1
Les trois méthodes sont dans [puissance.c](corrige/puissance.c) (1024 trois fois, valgrind sans fuite).

Un `double` n'est pas un pointeur : le C interdit la conversion `double` → `void *`. Et il y a deux arguments à transmettre. On passe donc l'**adresse** d'une structure.

| Méthode | Avantage | Inconvénient |
|---|---|---|
| globales | simple | un seul calcul à la fois |
| tas | résultat indépendant de l'appelant | il faut `free` |
| structure complète | aucun `malloc` | la structure doit vivre jusqu'au `join` |

## Ex. 2
1. **Course** sur `i` : `main` l'incrémente pendant que les threads le lisent. On peut voir 0, 1, 2, 3, des répétitions… De plus, la première boucle terminée, ce `i` n'existe plus.
2. 0, 1, 2 dans un **ordre quelconque**.
3. Seulement `hop` : `exit` tue **le processus entier**.
4. **Course** sur `x` pour le premier affichage (0 ou 42, comportement indéfini) ; le second est toujours 42, après le `join`.
5. **Faux** : `x` est sur la pile de `lancer`, qui peut avoir terminé quand le thread la lit.
6. **2**, toujours : le `join` impose l'ordre, donc pas de course.
7. **1** : la mémoire n'est pas partagée entre processus.

## Ex. 3
Code complet : [pairs_max.c](corrige/pairs_max.c).
- `maximum` renvoie une adresse **dans `tab`**, qui existe déjà : rien à allouer.
- Il faut `free` le résultat de `nb_pairs`, et **surtout pas** celui de `maximum` (il ne vient pas de `malloc`).
