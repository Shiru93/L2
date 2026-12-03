# Cours 7 : Tubes et redirections

> **Source :** CM7 · **À lire avant :** [cours 2](cours02.md), [cours 6](cours06.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- faire communiquer deux processus par un tube
- savoir quoi fermer, où et pourquoi
- rediriger avec `dup2` et écrire `cmd1 | cmd2`
- reconnaître les blocages

## L'idée en une phrase

**Un tube est une file d'octets à sens unique ; sa fin n'arrive que lorsque TOUTES les extrémités d'écriture sont fermées.**

## 1. Le tube

```c
int tube[2];
if (pipe(tube) < 0) { perror("pipe"); exit(1); }
```
```
   écrivain                              lecteur
 write(tube[1]) ──►  [ o c t e t s ]  ──► read(tube[0])
```
Mémo : 0 pour lire, comme l'entrée standard ; 1 pour écrire, comme la sortie standard.

| Situation | Effet |
|---|---|
| `read`, tube vide, un écrivain existe | **dort** |
| `read`, tube vide, plus d'écrivain | renvoie **0** |
| `write`, tube plein | **dort** |
| `write`, plus de lecteur | signal **SIGPIPE** (mort par défaut) |

Les limites des messages ne sont **pas** conservées : deux `write` peuvent arriver en un seul `read`. On échange donc souvent des **lignes**.

Un `write` d'au plus `PIPE_BUF` octets (4096 sous Linux, 512 garantis) est **atomique** : il n'est pas mélangé aux autres.

## 2. Le tube et `fork`

On crée le tube **avant** le `fork`, pour que l'enfant hérite des deux descripteurs.

```
après pipe + fork :                      après les close :
 parent : tube[0] tube[1]                 parent :    ✗    tube[1]
 enfant : tube[0] tube[1]                 enfant : tube[0]    ✗
```

Exemple complet : [07_crier.c](exemples/07_crier.c) (diapos 25 et 26).
```c
case 0:
	close(tube[1]);                  /* je n'écris pas */
	copier(tube[0], 1, 1);           /* lire jusqu'à 0, crier */
	...
}
close(tube[0]);                          /* je ne lis pas */
copier(0, tube[1], 0);
close(tube[1]);                          /* j'ai fini d'écrire */
wait(NULL);
```

### Pourquoi fermer est vital

Compte les **écrivains possibles** : tous les descripteurs `tube[1]` ouverts, dans **tous** les processus. Le lecteur n'obtient 0 que lorsque ce compte vaut zéro.

| Oubli | Conséquence |
|---|---|
| l'enfant lecteur garde `tube[1]` | il attend une fin que lui-même empêche |
| le parent ne ferme pas `tube[1]` avant `wait` | le parent attend l'enfant, qui attend le parent |

## 3. Redirections

`dup2(ancien, nouveau)` : `nouveau` désigne désormais **le même fichier** que `ancien`. (Si `nouveau` était ouvert, il est d'abord fermé.)

```
avant                      après dup2(3, 1)            après close(3)
0 ─► clavier               0 ─► clavier                0 ─► clavier
1 ─► terminal              1 ─► fichier                1 ─► fichier
2 ─► terminal              2 ─► terminal               2 ─► terminal
3 ─► fichier               3 ─► fichier
```

[07_redirection.c](exemples/07_redirection.c) : `printf` part dans le fichier **sans le savoir**, et `fprintf(stderr, ...)` reste sur le terminal. Une redirection **survit à `exec`** : c'est ainsi que le shell fait `ls > f`.

## 4. `cmd1 | cmd2`

```mermaid
graph LR
    A["enfant 1 : cmd1"] -->|tube| B["enfant 2 : cmd2"]
    P["parent : ferme tout, puis attend"]
```
```c
int tube[2];
pipe(tube);
if (fork() == 0) {                  /* cmd1 */
	dup2(tube[1], 1);
	close(tube[0]); close(tube[1]);
	execlp("cmd1", "cmd1", NULL);
	perror("cmd1"); exit(1);
}
if (fork() == 0) {                  /* cmd2 */
	dup2(tube[0], 0);
	close(tube[0]); close(tube[1]);
	execlp("cmd2", "cmd2", NULL);
	perror("cmd2"); exit(1);
}
close(tube[0]); close(tube[1]);     /* le parent ferme TOUT */
while (wait(NULL) != -1)
	;
```
*(Squelette : les tests de `pipe` et `fork` sont omis.)*

Retiens l'ordre dans chaque enfant : **`dup2`, `close` de tout, `exec`**.

Pour n commandes, il faut n − 1 tubes. La diapo 39 crée chaque tube juste avant d'en avoir besoin, et le parent ferme **au fur et à mesure** : les enfants suivants héritent de moins de descripteurs.

## 5. Deux sens, deux tubes

Un tube va dans un seul sens. Pour dialoguer : `aller` et `retour`.
```
 parent ──aller──► enfant
 parent ◄─retour── enfant
```

Deux dangers :
1. **Le tampon.** Si l'enfant utilise `printf`, sa réponse reste dans le tampon (un tube est *fully buffered*). Solutions : `write`, `fflush`, `setvbuf`, ou `stdbuf`.
2. **Le blocage croisé.** Si les deux écrivent beaucoup avant de lire, les deux tubes se remplissent et chacun dort dans `write`.

Le protocole le plus sûr : **une ligne envoyée, une ligne reçue**.

## 6. Tubes nommés

`mkfifo nom` (commande ou appel système) crée un fichier de type `p`. Deux processus **sans lien de parenté** peuvent s'en servir.

- `open` **bloque** jusqu'à ce que l'autre extrémité soit ouverte.
- Le contenu reste en RAM.
- `seq 1 100 >tube; grep 4 <tube` est un interblocage : la première commande attend un lecteur qui n'est pas encore lancé (diapo 31). Avec `&`, ça marche.

## Pièges

- Créer le tube **après** le `fork`.
- `dup2(1, tube[1])` : arguments inversés.
- `wait` **avant** d'avoir vidé le tube : l'enfant peut dormir dans `write`.
- `sort f > f` : le shell vide `f` avant de lancer `sort`.
- Voir les pièges 6, 9 et 16 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Qui doit fermer <code>tube[1]</code> pour que le lecteur voie la fin ?</summary>

> **Tous** les processus qui l'ont, lecteur compris.

</details>

<details><summary><b>2.</b> Que fait <code>dup2(fd, 0)</code> ?</summary>

> L'entrée standard devient le fichier décrit par `fd`.

</details>

<details><summary><b>3.</b> Pourquoi fermer <code>fd</code> après <code>dup2(fd, 1)</code> ?</summary>

> 1 désigne déjà ce fichier. Pour un tube, garder `fd` ouvert empêcherait la fin de fichier.

</details>

<details><summary><b>4.</b> Un enfant est mort avec le signal 13. Que s'est-il passé ?</summary>

> SIGPIPE : il a écrit dans un tube que plus personne ne lit.

</details>

<details><summary><b>5.</b> Deux enfants écrivent chacun des lignes de 100 octets, avec un <code>write</code> par ligne. Peuvent-elles se mélanger ?</summary>

> Non (100 ≤ PIPE_BUF), mais leur ordre est quelconque.

</details>

<details><summary><b>6.</b> Pour <code>a | b | c | d</code>, combien de tubes, de <code>fork</code> et de <code>dup2</code> ?</summary>

> 3 tubes, 4 `fork`, 6 `dup2`.

</details>

<details><summary><b>7.</b> Pourquoi <code>./prog | head -n 1</code> peut-il tuer <code>prog</code> ?</summary>

> `head` se termine après une ligne ; si `prog` écrit encore, il reçoit SIGPIPE.

</details>

## Pour t'entraîner

- TD : [TD7 bis](../td07_bis/sujet.md) · [TD7 d'origine](../../../../../n4/sys_expl/td/td7/td07_sujet.pdf)
- TP : [TP7 bis](../tp07_bis/sujet.md) · [TP7 d'origine](../../../../../n4/sys_expl/tp/tp7/tp07_sujet.pdf)

[← cours 6](cours06.md) · [cours 8 →](cours08.md)

**Next:** *interroge-moi sur le cours 7 de système* (study-quiz)
