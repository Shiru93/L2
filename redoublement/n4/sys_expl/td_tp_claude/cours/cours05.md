# Cours 5 : Mutex et grands problèmes de synchronisation

> **Source :** CM5 · **À lire avant :** [cours 4](cours04.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- protéger une section critique avec un mutex
- reconnaître et éviter un interblocage ou une famine
- retrouver les trois problèmes classiques derrière une « histoire »
- construire une barrière

## L'idée en une phrase

**Mutex pour protéger, sémaphore pour attendre.** Presque tous les problèmes se résolvent en combinant les deux, dans le bon ordre.

## 1. Section critique et mutex

Une **section critique** est une partie du code, pas forcément d'un seul tenant, où un thread doit être seul à accéder à une ressource. Un **mutex** la protège :

```c
pthread_mutex_t m;
pthread_mutex_init(&m, NULL);
pthread_mutex_lock(&m);     /* dort si un autre le tient */
++x;
pthread_mutex_unlock(&m);
pthread_mutex_destroy(&m);
```
[05_million_mutex.c](exemples/05_million_mutex.c) affiche 1000000 à chaque fois.

| | Mutex | Sémaphore |
|---|---|---|
| rendu par | **le même** thread | n'importe lequel |
| sert à | section critique | attendre, signaler, compter |

Trois règles :
1. **Tous** les accès à la variable passent par **le même** mutex, y compris les lectures.
2. La section critique est **la plus courte possible**.
3. *Tester puis agir* se fait sous **un seul** verrouillage. Entre `unlock` et le `lock` suivant, tout peut changer.

> ✏️ **Ma remarque.** La diapo 17 écrit `++(ab->incremente_moi)`, qui avance le **pointeur**. Je pense qu'il faut `++*(ab->incremente_moi)`.

## 2. Interblocage

Des acteurs s'attendent mutuellement, pour toujours. Le **dîner des philosophes** : chacun prend sa fourchette gauche, et attend la droite.
```mermaid
graph LR
    P0 -->|attend| P1
    P1 -->|attend| P2
    P2 -->|attend| P3
    P3 -->|attend| P4
    P4 -->|attend| P0
```
Un **cycle** d'attente = interblocage possible.

✏️ *Ajout (solution classique) :* **prendre les verrous toujours dans le même ordre**. Si tous prennent d'abord la fourchette de plus petit numéro, le philosophe 4 demande 0 avant 4, et le cycle est impossible.

Autre cause fréquente : **s'endormir sur un sémaphore en tenant un mutex**, alors que celui qui doit faire le `post` a besoin de ce mutex.

## 3. Famine

Le système avance, mais **un** acteur peut attendre indéfiniment. Ce n'est pas un interblocage, car les autres travaillent.

## 4. Problème 1 : producteurs et consommateurs

Un hangar de N places. Un producteur **consomme une place** et **produit un objet** ; le consommateur fait l'inverse. D'où deux sémaphores qui se répondent :

```
            places (N au départ)
   producteur ──wait──►          ◄──post── consommateur
              ──post──►          ◄──wait──
            choses (0 au départ)
```

```c
/* producteur */                    /* consommateur */
x = produire();
sem_wait(&places);                  sem_wait(&choses);
pthread_mutex_lock(&m);             pthread_mutex_lock(&m);
pile[hauteur++] = x;                x = pile[--hauteur];
pthread_mutex_unlock(&m);           pthread_mutex_unlock(&m);
sem_post(&choses);                  sem_post(&places);
                                    utiliser(x);
```
Version complète, avec 2 producteurs et 2 consommateurs : [05_pile.c](exemples/05_pile.c).

**Pourquoi trois objets ?**

| Objet | Empêche |
|---|---|
| `places` | de déborder |
| `choses` | de dépiler une pile vide |
| mutex | que deux threads abîment `hauteur` |

**Pourquoi `sem_wait` avant `lock` ?** Dans l'autre sens, un producteur qui trouve la pile pleine s'endort **avec le mutex**. Le consommateur ne peut plus entrer pour libérer une place : interblocage.

`produire` et `utiliser` sont **hors** du mutex : c'est ce qui permet le parallélisme.

## 5. Problème 2 : lecteurs et écrivains

Plusieurs lecteurs ensemble, **ou** un seul écrivain. L'analogie de la diapo 36 : la lumière de la bibliothèque.
- Le **premier** lecteur allume, le **dernier** éteint.
- Un écrivain n'entre que si la lumière est éteinte, et l'allume pour lui seul.

```c
/* bib_est_vide = 1 ; num_lect = 0 */
/* écrivain */                /* lecteur */
sem_wait(&bib_est_vide);      lock(&m);
ecrire();                     if (num_lect == 0) sem_wait(&bib_est_vide);
sem_post(&bib_est_vide);      ++num_lect;
                              unlock(&m);
                              lire();
                              lock(&m);
                              --num_lect;
                              if (num_lect == 0) sem_post(&bib_est_vide);
                              unlock(&m);
```

Ici, un lecteur dort **en tenant** le mutex. Est-ce grave ? Non : l'écrivain n'en a pas besoin pour faire `post`. Les autres lecteurs attendent derrière, ce qui est voulu.

`bib_est_vide` est un sémaphore et **pas** un mutex : le premier lecteur fait `wait`, mais c'est peut-être **un autre** qui fait `post`.

**Famine** : si des lecteurs arrivent sans cesse, l'écrivain n'entre jamais. Cherche un remède : comment empêcher les **nouveaux** lecteurs d'entrer quand un écrivain attend ?

<details><summary>Solution, à ouvrir après le TD5 bis</summary>

✏️ Un « tourniquet » : un sémaphore à 1 que chaque lecteur traverse (`wait` puis `post`), et que l'écrivain garde pendant qu'il attend et qu'il écrit.

</details>

## 6. Problème 3 : la barrière

> Vu en TP4 et TP5, pas dans le CM5.

N threads doivent tous être arrivés avant que l'un continue. Il faut un **compteur** (sous mutex), et un **sémaphore** pour attendre. Le dernier arrivé joue un rôle particulier. L'indice du TP5 : *« il arrive que chacun tienne la porte pour le suivant »*.

Si la barrière sert plusieurs fois (TP5, ex. 4), l'indice est : *« deux portillons : un pour entrer et un pour sortir »*. Cherche d'abord **pourquoi** un seul ne suffit pas.

<details><summary>Solution, à ouvrir après le TP5 bis</summary>

```c
/* à usage unique ; porte = 0 */
lock(&m);
if (++arrives == N)
	sem_post(&porte);      /* le dernier ouvre */
unlock(&m);
sem_wait(&porte);              /* je passe... */
sem_post(&porte);              /* ...et je tiens la porte au suivant */
```

À la fin, `porte` vaut 1 : elle est restée ouverte, donc on ne peut pas la réutiliser. Version réutilisable : le dernier à entrer ouvre l'entrée pour tous (N `post`), le dernier à sortir ouvre la sortie pour tous. Sans la seconde porte, un thread rapide ferait un tour de plus et volerait le jeton d'un retardataire.

</details>

## 7. Le double tampon (TP5)

Un thread **calcule** l'image suivante pendant qu'un autre **affiche** l'image courante. Deux tableaux, deux pointeurs qu'on **échange** (aucune copie), et un rendez-vous à chaque image : l'échange ne se fait que lorsque les deux ont fini.

## 8. Traiter un problème « avec une histoire »

1. **Variables partagées** → un mutex pour chacune (ou chaque groupe).
2. **« X attend que… »** → un sémaphore par phrase de ce type. Valeur initiale : combien de fois l'événement est-il déjà vrai ?
3. **Qui fait le `post` ?** Écris-le pour chaque `wait`. Il doit y avoir autant de `post` que de `wait`.
4. **Je dors en tenant un mutex ?** Vérifie que celui qui me réveille n'en a pas besoin.
5. **Actions longues** hors des sections critiques.
6. Teste à la main : deux arrivées simultanées, personne, tout le monde.

## Pièges

- `unlock` oublié sur un chemin de sortie (`return` au milieu).
- Protéger l'écriture mais pas la lecture.
- Deux mutex différents pour la **même** variable.
- Voir les pièges 14 et 15 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Pourquoi ne pas tout protéger avec un seul gros mutex ?</summary>

> Ce serait correct, mais un seul thread travaillerait à la fois.

</details>

<details><summary><b>2.</b> Quelle différence entre interblocage et famine ?</summary>

> Interblocage : plus personne n'avance. Famine : les autres avancent, un acteur attend sans fin.

</details>

<details><summary><b>3.</b> Dans la pile bornée, que valent <code>places + choses</code> quand personne n'est en train d'agir ?</summary>

> N, toujours.

</details>

<details><summary><b>4.</b> Peut-on remplacer le sémaphore <code>bib_est_vide</code> par un mutex ?</summary>

> Non : il n'est pas forcément libéré par le thread qui l'a pris.

</details>

<details><summary><b>5.</b> Que fait de particulier le <b>dernier</b> thread arrivé à une barrière ?</summary>

> Il constate que le compteur vaut N : c'est lui qui débloque les autres.

</details>

<details><summary><b>6.</b> Deux threads prennent m1 puis m2, un troisième m2 puis m1. Risque ?</summary>

> Interblocage, à cause de l'ordre différent.

</details>

<details><summary><b>7.</b> <code>lock; if (n &gt; 0) ok = 1; unlock; if (ok) { lock; n--; unlock; }</code> : est-ce correct ?</summary>

> Non : entre les deux sections, un autre thread a pu décrémenter `n`.

</details>

## Pour t'entraîner

- TD : [TD5 bis](../td05_bis/sujet.md) · [TD5 d'origine](../../../../../n4/sys_expl/td/td5/td05_sujet.pdf)
- TP : [TP5 bis](../tp05_bis/sujet.md) · [TP5 d'origine](../../../../../n4/sys_expl/tp/tp5/tp05_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 5](../../../../../n4/sys_expl/auto_evaluation/autoeval05.pdf) · [réponses de ton dossier, partie AE5](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 4](cours04.md) · [cours 6 →](cours06.md)

**Next:** *interroge-moi sur le cours 5 de système* (study-quiz)
