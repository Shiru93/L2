# Cours 3 : Threads

> **Source :** CM3 · **À lire avant :** [cours 1](cours01.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- manipuler `void *` et les pointeurs de fonction
- créer un thread, lui passer des données et récupérer un résultat
- découper un calcul entre K threads

## L'idée en une phrase

**Des threads sont plusieurs fils d'exécution dans un même processus : ils partagent la mémoire.** C'est leur force (communiquer est gratuit) et leur danger (cours 4).

## 1. Processus ou threads ?

```
   PROCESSUS                         THREADS
┌─ P ─────┐ ┌─ enfant ┐        ┌─ un seul processus ───────────┐
│ globales│ │ globales│        │  globales, tas, fichiers      │
│ tas     │ │ tas     │        │      partagés par tous        │
│ pile    │ │ pile    │        │ ┌ pile T0 ┐ ┌ pile T1 ┐       │
└─────────┘ └─────────┘        │ └─────────┘ └─────────┘       │
   deux mémoires               └───────────────────────────────┘
```

| | Processus | Thread |
|---|---|---|
| créer | `fork` | `pthread_create` |
| attendre | `wait` | `pthread_join` |
| mémoire | copiée | **partagée** |
| `exit` | termine ce processus | termine **tous** les threads |

[03_partage.c](exemples/03_partage.c) le montre, en faisant mettre 42 dans `x` :
```
après un processus : 1
après un thread    : 42
```

## 2. `void *` : une adresse sans type

| Autorisé | Interdit |
|---|---|
| `void *p = &x;` | `*p` : combien d'octets lire ? |
| `int *q = p;` (sans cast) | `p + 1` : de combien avancer ? |

Pour utiliser la donnée, on **redonne un type** : `int *q = p;`, puis `*q`.

Un pointeur de fonction de type `void *(*f)(void *)` désigne une fonction qui **prend** un `void *` et **renvoie** un `void *`. Le nom d'une fonction suffit : pas besoin de `&` (CM3, diapo 16).

## 3. Créer et attendre

```c
int pthread_create(pthread_t *thread, NULL, void *(*f)(void *), void *arg);
int pthread_join(pthread_t thread, void **retval);
```

```mermaid
sequenceDiagram
    participant M as thread initial
    participant T as nouveau thread
    M->>T: pthread_create avec f et arg
    Note over M,T: les deux s'exécutent en même temps
    T-->>M: return adresse
    Note over M: pthread_join met cette adresse dans ret
```

- Les deux fonctions renvoient **0** en cas de succès : on teste `!= 0`.
- Si `main` se termine sans `join`, **tous** les threads meurent.

> ✏️ **Ma remarque.** Le CM3 (diapo 25) dit que `pthread_create` remplit `errno`, et l'utilise avec `perror`. La norme POSIX dit plutôt que le code d'erreur est la **valeur renvoyée**. En examen, la forme du cours (`!= 0` puis `perror`) est celle que tu as apprise ; en vrai, `strerror(valeur_renvoyée)` est plus exact.

## 4. Donner plusieurs valeurs

On n'a qu'un `void *` : on passe donc l'**adresse d'une structure**.
```c
struct arg {
	int debut, fin;
	long resultat;
};

void *f(void *a)
{
	struct arg *x = a;
	/* x->debut, x->fin ... */
	return NULL;
}
```

### Où mettre la structure ?

| Endroit | Correct si… |
|---|---|
| pile de `main` | `main` fait `join` avant de finir |
| tas | quelqu'un fait `free` |
| variable globale | un seul calcul à la fois |

**Règle** : la donnée doit exister **aussi longtemps** que le thread s'en sert.

## 5. Récupérer un résultat

[03_resultat.c](exemples/03_resultat.c) (d'après la diapo 30) :
```c
void *f(void *arg)
{
	int *tab = arg;                    /* 1. retrouver le vrai type */
	int *resu = malloc(sizeof(int));   /* 2. un résultat qui survit */
	*resu = tab[0] + tab[1];
	return resu;                       /* 3. rendre son adresse */
}
/* main */
void *ret;
pthread_join(t, &ret);                     /* 4. récupérer l'adresse */
printf("%d\n", *(int *) ret);
free(ret);                                 /* 5. libérer */
```

Pourquoi `void **` ? `join` doit **modifier** ta variable `ret`, qui est un `void *`. Il lui faut donc son adresse.

## 6. Le piège de l'indice

```c
for (int i = 0; i < N; ++i)
	pthread_create(&th[i], NULL, f, &i);     /* FAUX */
```
Tous reçoivent **la même** adresse, et `i` change pendant qu'ils la lisent (CM4, diapos 23 à 26). Solution : une case par thread, qu'on ne modifie plus.
```c
int ids[N];
for (int i = 0; i < N; ++i) {
	ids[i] = i;
	pthread_create(&th[i], NULL, f, &ids[i]);
}
```

## 7. Découper entre K threads

Pour N éléments et le thread numéro d (de 0 à K − 1) :

| Découpage | Éléments du thread d | Adapté si |
|---|---|---|
| blocs | de `d*N/K` à `(d+1)*N/K` exclu | tous les éléments coûtent pareil |
| cyclique | d, d+K, d+2K… | le coût varie régulièrement |

Avec N = 10 et K = 4, les blocs sont [0,2[, [2,5[, [5,7[, [7,10[ : tout est couvert, sans trou ni doublon.

**Pour aller vite** (TP3) : chaque thread travaille dans ses **variables locales** et n'écrit son résultat dans la structure qu'**à la fin**. Au-delà du nombre de cœurs (`nproc`), ajouter des threads n'accélère plus.

## Pièges

- `return &variable_locale;` depuis un thread : cette pile n'existe plus.
- `join` **dans** la boucle de création : plus aucun parallélisme.
- `exit` dans un thread : tout le processus s'arrête.
- Voir aussi les pièges 3, 4 et 5 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Pourquoi la fonction d'un thread doit-elle avoir le type <code>void *f(void *)</code> ?</summary>

> `pthread_create` ne connaît que ce type : avec un `void *`, on peut passer l'adresse de n'importe quoi.

</details>

<details><summary><b>2.</b> Que partagent deux threads ? Que ne partagent-ils pas ?</summary>

> Globales, tas et fichiers ouverts sont partagés. Chacun a sa pile (et ses registres).

</details>

<details><summary><b>3.</b> Qui doit libérer un résultat alloué par un thread ?</summary>

> Celui qui l'utilise en dernier, en général le thread qui a fait `join`.

</details>

<details><summary><b>4.</b> Peut-on passer l'adresse d'une variable locale de <code>main</code> ?</summary>

> Oui, si `main` attend la fin du thread avant que cette variable disparaisse.

</details>

<details><summary><b>5.</b> Pourquoi <code>pthread_join</code> prend-il un <code>void **</code> ?</summary>

> Pour écrire dans une variable de type `void *`.

</details>

<details><summary><b>6.</b> Avec N = 7 et K = 3, quels sont les blocs ?</summary>

> [0,2[, [2,4[, [4,7[.

</details>

<details><summary><b>7.</b> Un thread modifie une variable et <code>main</code> l'affiche après <code>join</code>. Y a-t-il une course ?</summary>

> Non, `join` impose l'ordre.

</details>

## Pour t'entraîner

- TD : [TD3 bis](../td03_bis/sujet.md) · [TD3 d'origine](../../../../../n4/sys_expl/td/td3/td03_sujet.pdf)
- TP : [TP3 bis](../tp03_bis/sujet.md) · [TP3 d'origine](../../../../../n4/sys_expl/tp/tp3/tp03_sujet.pdf)
- Auto-évaluation du prof : [questionnaire 3](../../../../../n4/sys_expl/auto_evaluation/autoeval03.pdf) · [réponses de ton dossier, partie AE3](../../../../../n4/sys_expl/auto_evaluation/Corrections/systeme_reseaux.md)

[← cours 2](cours02.md) · [cours 4 →](cours04.md)

**Next:** *interroge-moi sur le cours 3 de système* (study-quiz)
