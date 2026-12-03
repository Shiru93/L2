# TP0 bis : arguments, environnement, répertoires, realloc

> Miroir du **TP0** (et résumé §6) · sur machine · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 0](../cours/cours00.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : args_envers
Affiche les arguments du **dernier au premier**, séparés par **un** espace, avec un saut de ligne à la fin. Chaque argument reste à l'endroit. Utilise seulement `putchar`.
```
$ ./args_envers a 'b c' d
d b c a
```
Combien d'octets sont affichés sans argument ?

## Exercice 2 : variable
`./variable NOM...` affiche la **valeur** de chaque variable d'environnement. `getenv` est interdit : parcours `environ`. Une variable absente donne un message sur la sortie d'erreur, et le statut final est 1 (2 si aucun argument).
```
$ HO=x ./variable HO ZZ
x
ZZ: variable absente
```
Teste aussi `env -i HOME=/a ./variable HO` : ton programme ne doit **pas** trouver `HOME`.

## Exercice 3 : inventaire
`./inventaire [REP...]` affiche, pour chaque répertoire, le nombre de fichiers visibles et cachés. Sans argument : le répertoire courant. Un répertoire illisible ne doit pas empêcher de traiter les suivants.
```
. : 8 visibles, 2 cachés
```
Le nombre de cachés n'est jamais inférieur à 2. Pourquoi ?

## Exercice 4 : plus_longue
Lit l'entrée standard avec `getchar`, puis affiche la **plus longue ligne** et son nombre d'octets (en cas d'égalité, la première).
- Les lignes ont une longueur quelconque : tableaux de 16 octets au départ, doublés par `realloc`.
- La dernière ligne peut ne pas finir par `'\n'`.
- Interdiction de recopier la ligne caractère par caractère quand elle devient la meilleure.

```bash
tr -d '\n' </usr/include/stdio.h | valgrind --leak-check=full ./plus_longue | tail -n 1
```
