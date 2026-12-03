# Cours 2 : exec, statuts, signaux et shell

> **Source :** CM2 · **À lire avant :** [cours 1](cours01.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- lancer un autre programme avec la famille `exec`
- décoder un statut de sortie
- expliquer comment fonctionne un shell

## L'idée en une phrase

**`fork` crée un processus sans changer de programme ; `exec` change de programme sans créer de processus.** Un shell combine les deux.

## 1. `exec` remplace tout

`exec` remplace la pile, le tas, les données **et** le code du processus. Le PID reste le même.

```
   avant exec                       après execlp("ls", "ls", "-l", NULL)
┌── PID 500 ───────┐              ┌── PID 500 ───────┐
│ ton code         │              │ code de ls       │
│ tes variables    │   ───────►   │ variables de ls  │
│ tampon de printf │              │ argv de ls       │
└──────────────────┘              └──────────────────┘
      gardés : PID, parent, fichiers ouverts, répertoire courant
```

Trois conséquences :
1. **`exec` ne revient jamais s'il réussit.** La ligne suivante ne sert qu'en cas d'erreur.
2. Un texte resté dans le tampon de `printf` est **perdu**.
3. Les redirections faites avant (cours 7) sont **conservées**.

## 2. La famille

| Lettre | Signification |
|---|---|
| `l` | *list* : arguments un par un, terminés par `NULL` |
| `v` | *vector* : un tableau terminé par `NULL` |
| `p` | cherche dans le `PATH` s'il n'y a pas de `/` dans le nom |
| `e` | on fournit l'environnement |

```c
execlp("ls", "ls", "-l", "/usr", NULL);
/*      │     └─ argv[0], par convention le nom du programme
        └─ quel fichier exécuter */

char *args[] = { "ls", "-l", "/usr", NULL };
execvp(args[0], args);
```

Laquelle choisir ? Arguments **connus à l'écriture** : `execlp`. Arguments **connus à l'exécution** (venant d'`argv`, ou d'une ligne lue) : `execvp`.

Astuce très utile : dans `./prog cmd a b`, l'adresse `argv + 1` est **déjà** un tableau correct `{"cmd", "a", "b", NULL}`.

## 3. Le schéma fork + exec + wait

Extrait de [02_lance.c](exemples/02_lance.c) :
```c
switch (fork()) {
case -1:
	perror("fork");
	return 1;
case 0:
	execvp(argv[1], argv + 1);
	perror(argv[1]);      /* exec a échoué */
	exit(127);            /* indispensable */
}
wait(&st);
```
```
$ ./02_lance zzz
zzz: No such file or directory
[statut 127]
```

> ✏️ **Ajout.** 127 pour « commande introuvable » est la convention des shells. Dans l'enfant, après un `exec` raté, `_exit` est plus sûr qu'`exit`, car il ne touche pas aux tampons et aux `FILE *` hérités du parent.

Quand ne **pas** faire de `fork` ? Quand le processus n'a plus rien à faire après la commande.

## 4. Lire le statut

`wait(&st)` range dans `st` **plusieurs informations codées**. On ne lit jamais `st` directement (CM2, diapo 31) :

```mermaid
graph TD
    S["après wait, dans st"] --> E{"WIFEXITED(st) ?"}
    E -->|oui| X["mort naturelle<br/>statut = WEXITSTATUS(st)"]
    E -->|non| K{"WIFSIGNALED(st) ?"}
    K -->|oui| T["tué<br/>signal = WTERMSIG(st)"]
```

Exemple : [02_statut.c](exemples/02_statut.c) affiche `sorti avec 7`, puis `tué par le signal 15`.

- Un statut tient sur **8 bits** : de 0 à 255.
- Le shell présente un signal `s` comme le statut `128 + s` (dans `$?`).

## 5. Signaux

Un signal est un message minimal, envoyé par un processus ou par le noyau.

| Signal | N° | Cause habituelle |
|---|---|---|
| SIGINT | 2 | Ctrl-C |
| SIGABRT | 6 | `abort()` |
| SIGKILL | 9 | mort immédiate |
| SIGSEGV | 11 | accès mémoire interdit |
| SIGPIPE | 13 | écriture dans un tube sans lecteur |
| SIGTERM | 15 | demande de terminaison (`kill` par défaut) |

`kill(pid, sig)` envoie un signal. Attention à `kill(-1, ...)` : **tous** tes processus (diapo 26).

Le duel de la diapo 24 (parent et enfant se tuent mutuellement après 3 secondes) montre une **situation de compétition** : l'un, l'autre, ou les deux peuvent mourir.

## 6. Comment marche un shell

```mermaid
graph LR
    A["afficher l'invite"] --> B["lire une ligne"]
    B --> C["découper en mots"]
    C --> D{"commande interne ?"}
    D -->|"oui : cd, exit"| E["l'exécuter soi-même"]
    D -->|non| F["fork + exec"]
    F --> G["wait, sauf en arrière-plan"]
    E --> A
    G --> A
```

**Découper** avec `strtok` :
```c
char *args[64];
int n = 0;
for (char *m = strtok(ligne, " \n"); m != NULL && n < 63; m = strtok(NULL, " \n"))
	args[n++] = m;
args[n] = NULL;       /* obligatoire pour execvp */
```
`strtok` **modifie** la ligne (il met des `'\0'` à la place des séparateurs) et garde **un seul** état caché. Pour deux découpages imbriqués, il faut `strtok_r`.

**Pourquoi `cd` est-il interne ?** Le répertoire courant appartient au processus. Un enfant ne changerait que le sien.

## 7. Le processus qui se relance lui-même

Un programme peut s'`exec` lui-même avec d'autres arguments. Pour compter les processus, sépare bien :
- chaque `fork` réussi **ajoute 1** processus ;
- chaque `exec` **n'en ajoute pas**, il fait recommencer `main`.

Exemple : un programme qui, pour k > 0, crée **un** enfant qui s'exécute avec k − 1 puis l'attend. Si v(k) est le nombre de processus, v(0) = 1 et v(k) = 1 + v(k − 1), donc v(k) = k + 1.

## Pièges

- Oublier `argv[0]` ou le `NULL` final.
- Oublier `exit` après un `exec` raté : deux processus exécutent alors le code du parent.
- `execv("ls", ...)` sans `p` : cherche `ls` dans le répertoire courant seulement.
- Utiliser `WEXITSTATUS` sans avoir testé `WIFEXITED`.
- Voir le piège 7 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Combien de processus <code>exec</code> crée-t-il ?</summary>

> Aucun.

</details>

<details><summary><b>2.</b> Quand la ligne après <code>execlp</code> est-elle exécutée ?</summary>

> Seulement si `execlp` a échoué.

</details>

<details><summary><b>3.</b> Pourquoi écrit-on deux fois <code>"ls"</code> dans <code>execlp("ls", "ls", NULL)</code> ?</summary>

> Le premier dit quel fichier exécuter, le second est `argv[0]`.

</details>

<details><summary><b>4.</b> Que vaut <code>WEXITSTATUS</code> après <code>exit(256)</code> ?</summary>

> 0 : seuls les 8 bits de poids faible sont gardés.

</details>

<details><summary><b>5.</b> Un fichier contient un script qui commence par <code>#!/bin/sh</code>. Que fait le noyau ?</summary>

> Il exécute `/bin/sh` en lui donnant le fichier à interpréter (il faut la permission x).

</details>

<details><summary><b>6.</b> Pourquoi un shell doit-il faire <code>fork</code> avant <code>exec</code> ?</summary>

> Sinon il serait remplacé par la commande et n'existerait plus ensuite.

</details>

<details><summary><b>7.</b> Peut-on savoir, avec <code>wait</code> seul, si l'enfant a réussi ?</summary>

> Oui, si on lui passe l'adresse d'un `int` : `WIFEXITED(st) && WEXITSTATUS(st) == 0`.

</details>

## Pour t'entraîner

- TD : [TD2 bis](../td02_bis/sujet.md) · [TD2 d'origine](../../../../../n4/sys_expl/td/td2/td02_sujet.pdf)
- TP : [TP2 bis](../tp02_bis/sujet.md) · [TP2 d'origine](../../../../../n4/sys_expl/tp/tp2/tp02_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 2](../../../../../n4/sys_expl/auto_evaluation/autoeval02.pdf) · [réponses de ton dossier, partie AE2](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 1](cours01.md) · [cours 3 →](cours03.md)

**Next:** *interroge-moi sur le cours 2 de système* (study-quiz)
