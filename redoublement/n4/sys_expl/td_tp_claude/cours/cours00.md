# Cours 0 : Le C dont tu as besoin en système

> **Source :** CM0 et CM2 (diapos 8 à 18) · **À lire avant :** rien · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- lire `argc`, `argv` et `environ`, et dessiner ce qu'ils contiennent
- manipuler pointeurs, `malloc`, `realloc` et `free` sans fuite
- parcourir un répertoire
- compiler et déboguer comme le demande le cours

## L'idée en une phrase

**La mémoire d'un processus est un très grand tableau d'octets, et un pointeur est un numéro de case.** Presque tous les bugs de ce module viennent d'un pointeur qui ne désigne pas ce qu'on croit.

## 1. Compiler

Le CM0 (diapo 13) demande :
```bash
gcc -Wall -Wvla -std=c99 -g prog.c -o prog
```

| Option | Rôle |
|---|---|
| `-Wall` | active les avertissements courants ; le code doit compiler **sans aucun avertissement** |
| `-Wvla` | signale `int t[n]` : les tableaux de taille variable sont interdits ici |
| `-std=c99` | standard C99 strict |
| `-g` | numéros de lignes pour valgrind |
| `-pthread` | dès qu'il y a des threads ou des sémaphores |

> ✏️ **Ajout (hors CM).** Avec `-std=c99` strict, des fonctions Unix ne sont plus déclarées. Mettre `#define _XOPEN_SOURCE 700` avant tout `#include` rend `strdup`, `strtok_r` et `getaddrinfo`, mais pas `usleep`. Le plus simple est de compiler avec `-std=gnu99`, comme dans les TP bis. Les exemples des cours compilent avec les deux.

**Valgrind** (diapo 15) trouve les fuites, les variables non initialisées et les accès hors limites :
```bash
valgrind --leak-check=full ./prog
```

## 2. Pointeurs

| Écriture | Se lit |
|---|---|
| `int *p;` | p contient l'adresse d'un int |
| `p = &i;` | mettre dans p l'adresse de i |
| `*p` | l'int qui se trouve à l'adresse p |
| `p + 1` | l'adresse de l'int **suivant** (4 octets plus loin) |
| `p[k]` | exactement `*(p + k)` |

Pourquoi passer une adresse à une fonction ? Deux raisons (diapos 11 à 13) : pour que la fonction **modifie** ta variable (`scanf("%d", &n)`), ou pour éviter de **copier** une grosse structure. Si la fonction ne fait que lire, on écrit `const`.

## 3. Les arguments : `argc` et `argv`

Pour `./00_argv x 'y z'` :

```
argc = 3

argv ──► ┌─────────┐
 argv[0] │    ●────┼──► "./00_argv"
 argv[1] │    ●────┼──► "x"
 argv[2] │    ●────┼──► "y z"        (le shell a enlevé les apostrophes)
 argv[3] │  NULL   │                 (toujours NULL à l'indice argc)
         └─────────┘
```

Chaque case est une adresse : `argv` est donc un `char **`. Le NULL final permet aussi de parcourir sans `argc` :
```c
for (char **p = argv; *p != NULL; ++p)
	printf("%s\n", *p);
```
- `p` avance de case en case ;
- `*p` est une chaîne (`char *`) ;
- `(*p)[0]`, ou `**p`, est son premier caractère.

## 4. L'environnement

`extern char **environ;` a **exactement la même forme** que `argv` : un tableau de chaînes `"CLE=valeur"` terminé par NULL. Il est transmis par défaut aux processus enfants.

| Commande | Effet |
|---|---|
| `X=1 ./prog` | ajoute X pour cette commande seulement |
| `export X=1` | ajoute X pour toutes les commandes suivantes |
| `env -i ./prog` | environnement vide |

Exemple complet : [00_argv.c](exemples/00_argv.c).

## 5. Mémoire dynamique

| Zone | Durée de vie | Exemple |
|---|---|---|
| pile | jusqu'à la fin de la fonction | variables locales |
| tas | jusqu'au `free` | `malloc`, `realloc` |
| données | tout le programme | variables globales, `static` |

### Le tableau qui grandit

On garde **deux** nombres : `n`, les cases utilisées, et `cap`, les cases réservées. Extrait de [00_croissance.c](exemples/00_croissance.c) :
```c
if (n == cap) {
	int *tmp = realloc(t, 2 * cap * sizeof(int));
	if (tmp == NULL) {
		perror("realloc");
		free(t);
		return 1;
	}
	t = tmp;
	cap *= 2;
}
t[n++] = x;
```
Avec 9 ajouts à partir de `cap` = 2 :

| ajout n° | 1 | 2 | 3 | 4 | 5 | 6-8 | 9 |
|---|---|---|---|---|---|---|---|
| `cap` | 2 | 2 | **4** | 4 | **8** | 8 | **16** |

Pourquoi doubler ? `realloc` peut recopier tout le tableau. En doublant, ces copies deviennent de plus en plus rares : un ajout coûte O(1) **en moyenne**.

Pourquoi `tmp` ? Si `realloc` échoue, il renvoie NULL mais l'ancien bloc existe **encore**. Avec `t = realloc(t, ...)`, tu perdrais son adresse.

## 6. Lire caractère par caractère

```c
int c;                              /* int, pas char */
while ((c = getchar()) != EOF)
	putchar(c);
```
`getchar` renvoie 257 réponses possibles : les 256 octets, **ou** EOF (−1). Un `char` n'en contient que 256.

## 7. Lire un répertoire

Toujours le même schéma : **ouvrir, lire jusqu'à NULL, fermer**.
```c
DIR *d = opendir(nom);
if (d == NULL) { perror(nom); return 1; }
struct dirent *ent;
while ((ent = readdir(d)) != NULL)
	printf("%s\n", ent->d_name);
closedir(d);
```
`d_name` est le nom de base **seul**. Pour ouvrir le fichier, il faut reconstruire `nom/d_name`. Les entrées `.` et `..` apparaissent aussi.

## 8. Signaler une erreur (CM2, diapos 4 à 6)

Un appel système qui échoue renvoie en général −1 et range un code dans `errno`. `perror("open")` affiche `open: ` suivi du message correspondant, sur la sortie d'erreur. Réflexe : **tester, `perror`, sortir avec un statut non nul**.

## Pièges

- `sizeof(s)` sur un `char *` vaut 8, la taille du **pointeur**. Pour une chaîne : `strlen(s)`.
- `malloc(strlen(s))` oublie le `'\0'` : il faut `+ 1`.
- Renvoyer l'adresse d'une variable locale : elle n'existe plus.
- Comparer deux chaînes avec `==` compare les **adresses** : utiliser `strcmp`.

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Que vaut <code>argv[argc]</code> ?</summary>

> `NULL`, toujours.

</details>

<details><summary><b>2.</b> Quel est le type de <code>argv[1]</code> ? De <code>argv[1][0]</code> ?</summary>

> `char *`, puis `char`.

</details>

<details><summary><b>3.</b> Pourquoi <code>int tab[n]</code> est-il interdit ici ?</summary>

> C'est un VLA : souvent sur la pile, optionnel depuis C11, et sans grand avantage sur un tableau fixe ou `malloc` (CM0, diapo 14).

</details>

<details><summary><b>4.</b> À partir d'une capacité de 16, en doublant, combien de <code>realloc</code> pour stocker 100 éléments ?</summary>

> 3 : 32, 64, 128.

</details>

<details><summary><b>5.</b> Que se passe-t-il si on oublie <code>free</code> à la fin du programme ?</summary>

> Le système récupère tout, mais valgrind signale une fuite. Dans un serveur qui ne s'arrête jamais, la mémoire finirait par manquer.

</details>

<details><summary><b>6.</b> <code>scanf("%d", n)</code> avec <code>int *n;</code> non initialisé : quel problème ?</summary>

> `n` contient une adresse quelconque : on écrit n'importe où (CM2, diapo 15).

</details>

## Pour t'entraîner

- TP : [TP0 bis](../tp00_bis/sujet.md) · [TP0 d'origine](../../../../../n4/sys_expl/tp/tp0/tp00_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 0](../../../../../n4/sys_expl/auto_evaluation/autoeval00.pdf) · [réponses de ton dossier, partie AE0](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[cours 1 →](cours01.md)

**Next:** *interroge-moi sur le cours 0 de système* (study-quiz)
