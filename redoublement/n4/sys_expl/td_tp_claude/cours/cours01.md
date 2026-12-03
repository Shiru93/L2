# Cours 1 : Processus, fork et wait

> **Source :** CM1 et CM2 · **À lire avant :** [cours 0](cours00.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- expliquer noyau, appel système et processus
- prévoir ce que fait un programme avec `fork`, en dessinant l'arbre
- synchroniser un parent avec ses enfants
- trouver la durée minimale d'un travail parallèle

## L'idée en une phrase

**`fork` photocopie le processus entier ; ensuite, deux processus indépendants repartent de la même ligne.**

## 1. Noyau et appels système

Le **noyau** est le programme qui gère les autres et le matériel. Il a le **monopole de l'accès au matériel** (CM1, diapo 7). Un processus qui a besoin de quelque chose (lire, écrire, créer un processus…) fait un **appel système** :

```mermaid
sequenceDiagram
    participant P as Processus (mode user)
    participant N as Noyau (mode sys)
    P->>N: appel système, par ex. read(0, buf, 10)
    Note over N: autorisé ? disponible ?<br/>sinon, endormir le processus
    N-->>P: valeur de retour (ou -1 et errno)
```

- `man 2 read` : appels système. `man 3 printf` : fonctions de bibliothèque.
- `strace ./prog` montre tous les appels système d'un processus.

## 2. Programme et processus

Un **programme** est un fichier inerte. Un **processus** est une instance de ce programme **en cours d'exécution** : mémoire propre, PID, propriétaire, état.

| État | Signification |
|---|---|
| R | s'exécute, ou attend son tour |
| S | dort en attendant un événement |
| T | mis en pause par un signal |
| Z | zombie : mort, mais pas encore attendu par son parent |

L'ordonnanceur donne le processeur à chacun à tour de rôle (round-robin, diapo 12). Conséquence capitale : **l'ordre d'exécution entre deux processus n'est jamais garanti**, sauf si tu l'imposes.

## 3. `fork`

```c
pid_t p = fork();
```

| Dans… | `p` vaut |
|---|---|
| l'enfant | 0 |
| le parent | le PID de l'enfant (> 0) |
| en cas d'échec | −1 (un seul processus) |

Schéma habituel du cours :
```c
switch (fork()) {
case -1:
	perror("fork");
	return 1;
case 0:
	/* enfant */
	exit(0);          /* sinon il continue après le switch ! */
}
/* parent */
```

### La mémoire est copiée

[01_copie.c](exemples/01_copie.c) : avant `fork`, `a` = 3 et `b` = 5. L'enfant fait `b = 42`, le parent `a = -2`.

```
            avant fork       après fork
            ┌─────────┐      ┌─ parent ──┐   ┌─ enfant ──┐
            │ a = 3   │ ───► │ a = -2    │   │ a = 3     │
            │ b = 5   │      │ b = 5     │   │ b = 42    │
            └─────────┘      └───────────┘   └───────────┘
```
```
enfant : a = 3, b = 42
parent : a = -2, b = 5
```
Les deux processus ne peuvent donc **pas** communiquer par leurs variables.

## 4. Dessiner l'arbre : la méthode

1. Trace la ligne de vie de P.
2. À chaque `fork`, ajoute un enfant. Note à côté **l'endroit** où il démarre et la valeur de ses variables, dont l'indice de boucle.
3. Continue **chaque** processus jusqu'à son `exit` ou `return`.
4. Compte seulement à la fin.

Appliquons-la à [01_boucle.c](exemples/01_boucle.c) :
```c
for (int i = 0; i < 2; ++i) {
	if (fork() == 0)
		printf("enfant né au tour %d\n", i);
	fflush(stdout);
}
```
```mermaid
graph TD
    P["P"] -->|"i = 0"| A["A, continue à i = 1"]
    P -->|"i = 1"| B["B, sort de la boucle"]
    A -->|"i = 1"| C["C, sort de la boucle"]
```
A naît au tour 0 et **hérite de i = 0** : il fait donc lui aussi le tour 1. Résultat : 1 ligne « tour 0 », 2 lignes « tour 1 », 4 processus. Avec n tours, chaque tour **double** le nombre de processus : 2ⁿ.

Pour compter en fonction de n, pose-toi une seule question : *qui continue la boucle ?*

| Qui continue | Forme |
|---|---|
| parent et enfant | doublement à chaque tour |
| seulement le parent (l'enfant sort) | étoile |
| seulement l'enfant (le parent sort) | chaîne |

## 5. Mourir et attendre

Un processus meurt par `return` depuis `main`, par `exit(n)`, ou par un signal. `n` est son **statut** : 0 si tout va bien.

`wait(&st)` :
- **endort** le parent jusqu'à la mort d'un enfant ;
- revient immédiatement si un enfant est déjà mort ;
- renvoie son PID, ou **−1 s'il n'y a plus d'enfant**.

Pour attendre tous ses enfants, même sans les compter :
```c
while (wait(NULL) != -1)
	;
```

- **Zombie** : enfant mort, parent vivant qui ne l'a pas attendu. Le noyau garde son statut (CM2, diapo 43).
- ✏️ *Ajout :* **orphelin** : enfant vivant, parent mort. Il est adopté, en général par le processus 1.

## 6. Le tampon de `printf`

`printf` écrit d'abord dans un **tampon en mémoire**. Or `fork` copie la mémoire… donc aussi le tampon.

| Sortie | Le tampon est vidé |
|---|---|
| terminal | à chaque `'\n'` |
| fichier ou tube | quand il est plein, ou à la fin du processus |

Un texte encore dans le tampon au moment du `fork` sera affiché **deux fois**. Remède : `fflush(stdout)` avant le `fork`. Le cours 6 explique tout cela en détail.

## 7. Paralléliser un travail

Exemple : A dure 2, B dure 3, C (durée 1) attend A et B, D (durée 4) est indépendante.
```mermaid
graph LR
    A["A : 2"] --> C["C : 1"]
    B["B : 3"] --> C
    D["D : 4"]
```
- Séquentiel : 2 + 3 + 1 + 4 = **10**.
- Minimum : le **chemin le plus long** (chemin critique) : max(3 + 1, 4) = **4**.
- Accélérer A ne sert à rien : A n'est sur aucun chemin de longueur 4.

Avec des processus : un `fork` par branche parallèle, des `wait` aux endroits où les branches se rejoignent.

## Pièges

- Oublier `exit` dans l'enfant : il exécute le code du parent.
- Croire que le parent passe en premier : rien ne le garantit.
- `wait` dans la boucle de création : les enfants s'exécutent l'un après l'autre.
- Voir aussi le piège 8 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Que renvoie <code>fork</code> dans l'enfant ? Comment obtient-il le PID de son parent ?</summary>

> 0. Avec `getppid()`.

</details>

<details><summary><b>2.</b> Trois <code>fork();</code> à la suite, sans condition : combien de processus ?</summary>

> 2³ = 8.

</details>

<details><summary><b>3.</b> Un enfant modifie une variable globale. Le parent le voit-il ?</summary>

> Non, chacun a sa copie.

</details>

<details><summary><b>4.</b> Comment un parent sait-il qu'il n'a plus d'enfant à attendre ?</summary>

> `wait` renvoie −1.

</details>

<details><summary><b>5.</b> Deux enfants dorment 1 s et 3 s ; le parent les attend. Durée totale ?</summary>

> 3 s : ils dorment en même temps.

</details>

<details><summary><b>6.</b> Qu'est-ce qu'un zombie, et comment disparaît-il ?</summary>

> Un processus mort que son parent n'a pas attendu. Il disparaît quand le parent fait `wait` (ou meurt : le processus adoptif l'attend alors).

</details>

<details><summary><b>7.</b> Pourquoi <code>printf("x"); fork();</code> affiche-t-il <code>xx</code> ?</summary>

> Le `x` est dans le tampon, sans `\n` : le tampon est copié, puis vidé par les deux processus.

</details>

## Pour t'entraîner

- TD : [TD1 bis](../td01_bis/sujet.md) · [TD1 d'origine](../../../../../n4/sys_expl/td/td1/td01.pdf)
- TP : [TP1 bis](../tp01_bis/sujet.md) · [TP1 d'origine](../../../../../n4/sys_expl/tp/tp1/tp01_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 1](../../../../../n4/sys_expl/auto_evaluation/autoeval01.pdf) · [réponses de ton dossier, partie AE1](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 0](cours00.md) · [cours 2 →](cours02.md)

**Next:** *interroge-moi sur le cours 1 de système* (study-quiz)
