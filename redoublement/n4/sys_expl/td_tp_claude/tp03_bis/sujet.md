# TP3 bis : threads et parallélisme

> Miroir du **TP3** · résumé §4 · sur machine · 2 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 3](../cours/cours03.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : extrêmes
[extremes.c](squelettes/extremes.c) calcule le minimum et le maximum l'un après l'autre. Fais-les calculer par deux threads, qui renvoient chacun l'adresse d'un `int` alloué sur le tas. Vérifie avec `valgrind --leak-check=full`.

## Exercice 2 : lettres
[lettres.c](squelettes/lettres.c) compte les lettres d'un texte de 100 millions de caractères.

1. Découpe le texte en K **blocs contigus** (`#ifndef K`). Attention : K ne divise pas toujours N.
2. Première version, volontairement fausse : tous les threads incrémentent le **même** tableau global, sans protection. Que constates-tu ?
3. Deuxième version : un mutex autour de chaque incrément. Mesure le temps.
4. Troisième version : chaque thread compte dans un tableau **local**, puis le range dans sa structure à la fin. `main` additionne. Mesure.
5. Vérifie que la sortie est identique à la version séquentielle, avec `-DK=7 -DN=1000003` aussi.

## Exercice 3 : répartir équitablement
[premiers.c](squelettes/premiers.c) compte les nombres premiers jusqu'à 6 millions.

1. Fais une version par **blocs contigus**, où chaque thread mesure sa durée (`clock_gettime(CLOCK_MONOTONIC, ...)`). Les threads finissent-ils en même temps ? Pourquoi ?
2. Distribue les entiers un par un (thread d : d, d + K, d + 2K…) avec K = 4. Quels threads n'ont presque rien à faire ?
3. Distribue plutôt des paquets de 1000. Compare les trois temps.
4. Essaie K = 1, 2, 4, 8, 16, 64. Compare avec `nproc`.
