# Cours 6 : Entrées-sorties et tampons

> **Source :** CM6 et début du CM7 · **À lire avant :** [cours 0](cours00.md), [cours 1](cours01.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- utiliser `open`, `read`, `write`, `close`
- calculer des permissions avec l'umask
- expliquer quand un `printf` est vraiment écrit

## L'idée en une phrase

**Un descripteur est un petit entier qui désigne un fichier ouvert ; `read` et `write` ne connaissent que des octets.**

## 1. La table des fichiers ouverts

Le noyau en tient une par processus :

| Descripteur | Fichier |
|---|---|
| 0 | entrée standard |
| 1 | sortie standard |
| 2 | sortie d'erreur |
| 3 | le premier fichier que tu ouvres |

`open` renvoie le **plus petit** numéro libre. Le noyau retient aussi la **position** dans le fichier : chaque `read` ou `write` la fait avancer.

## 2. `open` et `close`

```c
int fd = open(nom, O_RDONLY);
if (fd < 0) { perror(nom); return 1; }
...
close(fd);
```

| Option | Effet |
|---|---|
| `O_RDONLY`, `O_WRONLY`, `O_RDWR` | une des trois, obligatoire |
| `O_CREAT` | créer s'il n'existe pas (exige un **3ᵉ argument**) |
| `O_TRUNC` | vider s'il existe |
| `O_APPEND` | écrire toujours à la fin |
| `O_EXCL` | avec `O_CREAT` : échouer s'il existe |

On les combine avec `|`.

### Permissions

Trois chiffres octaux : propriétaire, groupe, autres. r = 4, w = 2, x = 1.

**Permissions réelles = demandées, moins l'umask** (précisément `mode & ~umask`) :

| Demandé | umask | Résultat |
|---|---|---|
| 0666 | 022 | 0644 `rw-r--r--` |
| 0777 | 022 | 0755 `rwxr-xr-x` |
| 0666 | 077 | 0600 `rw-------` |

## 3. `read`

```c
ssize_t n = read(fd, buf, taille);
```

| `n` | Signification |
|---|---|
| > 0 | n octets lus, **peut-être moins** que demandé |
| 0 | **fin de fichier** |
| −1 | erreur |

[06_quatre.c](exemples/06_quatre.c) lit par 4 un fichier de 7 octets (`Lol !!` et `'\n'`) :
```
descripteur 3, n = 4
descripteur 3, n = 3
descripteur 3, n = 0
```

- `read` n'ajoute **pas** de `'\0'`. Pour `printf("%s")`, lis au plus `taille - 1` et fais `buf[n] = '\0'`.
- Sur un terminal, un tube ou une socket, `read` est **bloquant** quand il n'y a rien à lire.

## 4. `write`, et la boucle de copie

`write` peut écrire **moins** que demandé. La version rigoureuse :
```c
char buf[4096];
ssize_t n;
while ((n = read(in, buf, sizeof(buf))) > 0) {
	ssize_t fait = 0;
	while (fait < n) {
		ssize_t w = write(out, buf + fait, n - fait);
		if (w < 0) { perror("write"); exit(1); }
		fait += w;
	}
}
if (n < 0) { perror("read"); exit(1); }
```
On écrit **n** octets, jamais `sizeof(buf)` : le dernier bloc est presque toujours incomplet.

### Le mot coupé en deux

Un bloc de 4096 octets peut finir au milieu d'un mot. Toute information qui doit traverser deux blocs (« suis-je dans un mot ? », « à quelle ligne ? ») se garde dans une variable déclarée **hors** de la boucle.

## 5. Deux niveaux

```
   printf, putchar, fgets            ← stdio.h : FILE *, tampon
          │
          ▼  quand le tampon est plein ou vidé
   write, read                       ← appels système : descripteurs
          │
          ▼
        noyau
```

| | `stdio.h` | Unix |
|---|---|---|
| ouvrir | `fopen` → `FILE *` | `open` → `int` |
| fermer | `fclose` (vide le tampon) | `close` |
| lire | `fgetc`, `fgets`, `fread`, `fscanf` | `read` |
| écrire | `fputc`, `fputs`, `fwrite`, `fprintf` | `write` |
| tampon | oui | non |

Un appel système coûte cher : lire 1 Mo octet par octet avec `read` en fait un million. Avec un tampon de 4096, environ 256.

## 6. Les trois modes

| Mode | Vidé quand | Par défaut pour |
|---|---|---|
| *fully buffered* | tampon plein, ou fermeture | fichiers, **tubes** |
| *line buffered* | `'\n'`, ou tampon plein | stdout sur le terminal |
| *unbuffered* | tout de suite | stderr |

Un tampon est aussi vidé par `fflush(f)`, `fclose(f)`, `exit` et la fin de `main`. **Pas** par `_exit`, un signal mortel ou `exec`.

### À prévoir : [06_tampon.c](exemples/06_tampon.c)
```c
printf("un ");
write(1, "deux ", 5);
printf("trois\n");
```
Affichage : `deux un trois`. Le premier `printf` reste dans le tampon, alors que `write` part immédiatement. **Ne mélange pas** `printf` et `write` sur le même descripteur.

### Changer de mode
```c
setvbuf(stdout, NULL, _IOLBF, 0);   /* ligne */
setvbuf(stdout, NULL, _IONBF, 0);   /* aucun tampon */
```
À faire avant toute écriture. Dans le shell : `stdbuf -oL cmd`.

## 7. Le tampon de lecture

Pour lire un entier, il faut lire **un caractère de trop** pour savoir qu'il est fini (`12a` : le `a`). `ungetc(c, f)` le « remet ». C'est possible car un tampon le garde en mémoire ; avec `read` seul, l'octet serait perdu.

Fabriquer son propre `getchar` (TD6) demande : un tableau, le nombre d'octets valides, la position du prochain. On n'appelle `read` que lorsque tout est consommé.

## Pièges

- Oublier le 3ᵉ argument d'`open` avec `O_CREAT`.
- Écrire `0644` sans le 0 : c'est alors un nombre décimal.
- Ranger le résultat de `getchar` dans un `char`.
- `write(1, s, sizeof(s))` sur un `char *`.
- Voir les pièges 8 à 10 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Que renvoie <code>read</code> en fin de fichier ? Au clavier après Ctrl-D en début de ligne ?</summary>

> 0 dans les deux cas.

</details>

<details><summary><b>2.</b> Pourquoi <code>read</code> renvoie-t-il un <code>ssize_t</code> et pas un <code>size_t</code> ?</summary>

> Il doit pouvoir valoir −1.

</details>

<details><summary><b>3.</b> umask 027, <code>open(..., O_CREAT, 0666)</code> : permissions ?</summary>

> 0640 : `rw-r-----`.

</details>

<details><summary><b>4.</b> Quelle différence entre <code>O_TRUNC</code> et <code>O_APPEND</code> ?</summary>

> Le premier vide le fichier, le second garde le contenu et écrit à la fin.

</details>

<details><summary><b>5.</b> Un programme affiche <code>abc</code> sans <code>\n</code> puis est tué par SIGKILL. Que voit-on sur le terminal ?</summary>

> Rien : `abc` était dans le tampon.

</details>

<details><summary><b>6.</b> <code>./prog | cat</code> n'affiche rien pendant longtemps, mais <code>./prog</code> affiche au fur et à mesure. Pourquoi ?</summary>

> Vers un tube, stdout est *fully buffered*.

</details>

<details><summary><b>7.</b> Combien de <code>read</code> pour un fichier de 10 000 octets, par blocs de 4096 ?</summary>

> 4 : 4096, 4096, 1808, puis 0.

</details>

## Pour t'entraîner

- TD : [TD6 bis](../td06_bis/sujet.md) · [TD6 d'origine](../../../../../n4/sys_expl/td/td6/td06_sujet.pdf)
- TP : [TP6 bis](../tp06_bis/sujet.md) · [TP6 d'origine](../../../../../n4/sys_expl/tp/tp6/tp06_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 6](../../../../../n4/sys_expl/auto_evaluation/autoeval06.pdf) · [réponses de ton dossier, partie AE6](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 5](cours05.md) · [cours 7 →](cours07.md)

**Next:** *interroge-moi sur le cours 6 de système* (study-quiz)
