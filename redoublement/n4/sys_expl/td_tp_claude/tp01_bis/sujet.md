# TP1 bis : fork et wait

> Miroir du **TP1 et TP1+** · résumé §3 · sur machine · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 1](../cours/cours01.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : le petit déjeuner
[petit_dejeuner.c](squelettes/petit_dejeuner.c) prend 10 secondes. Avec `fork` et `wait` uniquement, descends au minimum (dépendances : TD1 bis, ex. 1). Mesure avec `time`.

1. Pourquoi `user` et `sys` sont-ils presque nuls ?
2. Tu peux l'atteindre avec **un seul** `fork`. Comment ? (Compare avec le TD1 bis, ex. 1, question 4.)
3. Enlève `setvbuf` et lance `./petit_dejeuner | cat`. Qu'est-ce qui change, et pourquoi ?

## Exercice 2 : l'appel
Le parent crée 4 enfants, qui dorment 3, 1, 4 et 2 secondes, puis renvoient cette durée comme statut. Le parent affiche les statuts **dans l'ordre de création**, puis leur somme. Utilise `waitpid(pid, &st, 0)` (`man 2 waitpid`).

1. À quelle date **prédis**-tu chaque affichage ? Vérifie.
2. L'enfant 1 meurt à t = 1. Dans quel état est-il jusqu'à ce que le parent l'attende ? Regarde avec `ps` dans un autre terminal.
3. Que changerait `wait` à la place de `waitpid` ?

## Exercice 3 : compter avec des statuts
`./premiers K` compte les nombres premiers de 1 à 100 × K, avec un enfant par centaine. Chaque enfant renvoie son compte par son **statut de sortie**.

1. Pourquoi est-ce possible ici ? Et avec un seul enfant pour les nombres de 1 à 10 000 ?
2. Vérifie : `./premiers 10` affiche 168.
3. Que doit faire le parent si un enfant est tué par un signal ?

## Exercice 4 : poids (bonus, fichiers)
`./poids [REP]` parcourt récursivement un répertoire et affiche le nombre de fichiers normaux, de répertoires (racine comprise), et la taille totale des fichiers. **Ne suis pas** les liens symboliques.

Compare avec `find REP -type f | wc -l` et `find REP -type d | wc -l`.
