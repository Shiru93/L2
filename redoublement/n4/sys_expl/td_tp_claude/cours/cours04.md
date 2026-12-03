# Cours 4 : Compétition et sémaphores

> **Source :** CM4 · **À lire avant :** [cours 3](cours03.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- repérer une situation de compétition
- expliquer pourquoi `++x` n'est pas atomique
- choisir la valeur initiale d'un sémaphore
- imposer un ordre, une alternance, un graphe de dépendances

## L'idée en une phrase

**Sans synchronisation, tous les ordres sont possibles ; un sémaphore sert à interdire les mauvais.**

## 1. Situation de compétition

**Indéterminisme** : le résultat ne dépend pas seulement de l'entrée. **Situation de compétition** : il dépend de l'ordre, arbitraire, dans lequel les acteurs agissent (CM4, diapos 5 et 6).

Entre threads, il y a compétition dès que :
- plusieurs accèdent à la **même case mémoire** (ou au même fichier) ;
- et **au moins un** écrit.

## 2. `++x` se fait en trois temps

[04_million.c](exemples/04_million.c) fait incrémenter un compteur un million de fois par plusieurs threads. Trois exécutions, par exemple : 183379, 357001, 178389. Voici pourquoi :

| Temps | Thread 1 | Thread 2 | `x` en mémoire |
|---|---|---|---|
| 1 | charge x : 100 | | 100 |
| 2 | ajoute 1 : 101 | | 100 |
| 3 | | charge x : 100 | 100 |
| 4 | | ajoute 1 : 101 | 100 |
| 5 | | range 101 | 101 |
| 6 | range 101 | | **101**, au lieu de 102 |

Une opération est **atomique** si personne ne peut s'intercaler au milieu. `++x` ne l'est pas.

> Un programme faux peut donner le bon résultat. « Ça marche chez moi » ne prouve **rien** en programmation concurrente.

## 3. Attendre sans brûler le processeur

```c
while (!fini)          /* attente active : À ÉVITER */
	;
```
Le processeur tourne pour rien. On utilise un appel **bloquant** : le noyau endort le thread, puis le réveille quand la condition est vraie. Exemples : `wait`, `pthread_join`, `read` dans un tube, et `sem_wait`.

## 4. Le sémaphore

C'est un **compteur ≥ 0** qu'on ne lit jamais directement. Imagine un bol de jetons :

| Opération | Effet |
|---|---|
| `sem_init(&s, 0, v)` | met v jetons dans le bol |
| `sem_wait(&s)` | prend un jeton ; **dort** s'il n'y en a pas |
| `sem_post(&s)` | remet un jeton ; réveille **un** dormeur s'il y en a |
| `sem_destroy(&s)` | détruit le bol |

`sem_wait` et `sem_post` sont atomiques.

### Choisir la valeur initiale

Demande-toi : **combien de fois peut-on passer avant que quelqu'un fasse un `post` ?**

| Valeur | Sens | Usage |
|---|---|---|
| 0 | l'événement n'a pas eu lieu | attendre un résultat |
| 1 | une seule personne à la fois | section critique |
| n | n ressources disponibles | places, produits |

## 5. Les quatre motifs

### Motif A : X avant Y
```c
/* s = 0 */
void *fx(void *a) { X(); sem_post(&s); ... }
void *fy(void *a) { preparer(); sem_wait(&s); Y(); ... }
```
Si Y arrive le premier, il dort. Si X arrive le premier, son jeton **attend** Y. Les deux cas sont bons.

### Motif B : exclusion mutuelle
```c
/* s = 1 */
sem_wait(&s);
++x;
sem_post(&s);
```

### Motif C : alternance
Alice produit une lettre, Bob l'utilise, et ainsi de suite (diapos 38 à 42). Il faut **deux** sémaphores, car chacun doit attendre l'autre :

```mermaid
sequenceDiagram
    participant A as Alice
    participant B as Bob
    Note over A,B: s[0] = 0 (produit), s[1] = 1 (Bob est prêt)
    A->>A: wait(s[1])
    A->>B: écrit 'A', post(s[0])
    B->>B: wait(s[0]), affiche
    B->>A: post(s[1])
    A->>A: wait(s[1]) ...
```
Programme complet, testé : [04_alphabet.c](exemples/04_alphabet.c).

### Motif D : rendez-vous à deux
Chacun annonce son arrivée, **puis** attend l'autre.
```c
/* arrive1 = arrive2 = 0 */
T1 : sem_post(&arrive1); sem_wait(&arrive2);
T2 : sem_post(&arrive2); sem_wait(&arrive1);
```
Si chacun attend **avant** d'annoncer, les deux dorment pour toujours : interblocage.

## 6. Un graphe de dépendances

Méthode, sur l'exemple U → W, V → W, V → Z :
```mermaid
graph LR
    U --> W
    V --> W
    V --> Z
```
1. **Une flèche = une attente.** Une tâche attend tous ses prédécesseurs.
2. **Regroupe** en un thread les tâches qui se suivent (par exemple U puis W) : pas de sémaphore entre elles.
3. Pour chaque flèche entre deux threads : un sémaphore à 0, `post` après la source, `wait` avant la cible.
4. Un résultat attendu par **k** tâches demande **k** `post`, car chaque `wait` consomme un jeton.

Ici : T1 = U puis W ; T2 = V puis Z. Une seule flèche relie deux threads, V → W.
```c
/* v_fini = 0 */
T1 : U(); sem_wait(&v_fini); W();
T2 : V(); sem_post(&v_fini); Z();
```
Deux threads, un sémaphore, et toutes les contraintes sont respectées.

**Combien de threads au minimum ?** Au moins autant que de tâches simultanées dans l'ordre le plus rapide.

## 7. Vérifier à la main

Pour un exercice « que se passe-t-il si X = …, Y = … ? » :
1. Écris la valeur de chaque sémaphore.
2. À chaque étape, liste **les threads qui peuvent avancer**.
3. Un seul choix à chaque étape : l'ordre est **déterminé**. Plusieurs choix : **compétition**. Aucun, alors que tout n'est pas fini : **interblocage**.

## Pièges

- Initialiser à 1 un sémaphore « événement » : le premier `wait` passe sans attendre.
- Un seul `post` pour deux threads qui attendent.
- `sem_wait` trop tôt : on perd le parallélisme. Fais le travail indépendant **avant**.
- Voir les pièges 1 et 2 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Deux threads lisent la même variable, personne n'écrit. Compétition ?</summary>

> Non, il faut au moins une écriture.

</details>

<details><summary><b>2.</b> Que fait <code>sem_post</code> si personne n'attend ?</summary>

> Il ajoute un jeton, qui sera pris par un futur `sem_wait`.

</details>

<details><summary><b>3.</b> Valeur initiale pour « 5 imprimantes disponibles » ? Pour « attendre la fin de A » ?</summary>

> 5, puis 0.

</details>

<details><summary><b>4.</b> Pourquoi l'alternance demande-t-elle deux sémaphores ?</summary>

> Chaque thread attend un événement différent : « c'est produit » et « c'est utilisé ».

</details>

<details><summary><b>5.</b> T1 fait <code>wait(a); post(b)</code>, T2 fait <code>wait(b); post(a)</code>, avec a = b = 0. Que se passe-t-il ?</summary>

> Interblocage : chacun attend un jeton que l'autre ne posera qu'après.

</details>

<details><summary><b>6.</b> Pourquoi l'attente active est-elle mauvaise, même si elle « marche » ?</summary>

> Elle occupe un processeur sans rien faire d'utile (et lit une variable partagée sans protection).

</details>

<details><summary><b>7.</b> Un sémaphore vaut 2 et trois threads font <code>sem_wait</code>. Combien dorment ?</summary>

> Un.

</details>

## Pour t'entraîner

- TD : [TD4 bis](../td04_bis/sujet.md) · [TD4 d'origine](../../../../../n4/sys_expl/td/td4/td04_sujet.pdf)
- TP : [TP4 bis](../tp04_bis/sujet.md) · [TP4 d'origine](../../../../../n4/sys_expl/tp/tp4/tp04_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 4](../../../../../n4/sys_expl/auto_evaluation/autoeval04.pdf) · [réponses de ton dossier, partie AE4](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 3](cours03.md) · [cours 5 →](cours05.md)

**Next:** *interroge-moi sur le cours 4 de système* (study-quiz)
