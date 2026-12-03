# TD4 bis : corrigé

## Ex. 1 ([ex1.c](corrige/ex1.c))
1. `ping pong ping pong`, toujours.
2. `pong ping pong ping`, toujours.
3. **Interblocage** : les deux dorment tout de suite, rien ne s'affiche.
4. Deux jetons circulent, plusieurs ordres sont possibles. `ping ping pong pong` **n'en fait pas** partie : au départ `a` ne vaut que 1, et le deuxième `ping` a besoin d'un jeton que seul un `pong` peut poster après son affichage. Les ordres possibles sont `ping pong ping pong`, `ping pong pong ping`, `pong ping ping pong`, `pong ping pong ping`. Les deux premiers affichages passent avant les deux seconds, et chaque paire est dans un ordre libre.
5. `ping` poste `b` deux fois : le 3ᵉ tour de `pong` bloque pour toujours, et `main` aussi sur le `join`.
6. `ping ping`, puis `pong` bloque (b reste à 0), et `main` aussi.

## Ex. 2 ([ex2.c](corrige/ex2.c), 300 essais)
1. `a_fini` et `b_fini` à 0 ; C fait un `wait` sur chacun, **après** son boulot.
2. Un seul sémaphore `s` à 0 : A et B font chacun `post(&s)`, et C fait **deux** `wait(&s)`.
3. **Deux** `post` : chaque `wait` consomme un jeton. Avec un seul, B ou C resterait bloqué.

## Ex. 3
1. f1 prend m1, f2 prend m2, f3 prend m3 : chacun attend le verrou du suivant.
2. Non : f2 ne demande jamais m1, il finit donc toujours par rendre m2.
3. Dans **f3**, prendre m1 **avant** m3. Tous suivent alors l'ordre m1 < m2 < m3, et un cycle d'attente est impossible.
4. Non. Les tests ne couvrent que certains ordonnancements.

## Ex. 4 ([ex4.c](corrige/ex4.c), mesuré à 5 s)
1. Séquentiel : 10. Minimum : M → T → R → F = 1 + 1 + 2 + 1 = **5**.
2. **3** : {M, D, F}, {T, R} et {S}. Deux ne suffisent pas : pour finir à 5, tout sauf F doit être fait avant t = 4. Cela fait 9 unités de travail, or deux threads n'en offrent que 8.
3. Deux sémaphores : `m_fini` et `r_fini`. Pour S, un `pthread_join` suffit (r_fini aussi pourrait être remplacé par un `join`).
