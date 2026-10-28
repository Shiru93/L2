# Prog4 : partiel blanc (3 h, sans document)

> Même format que le partiel de mai 2026. Barème sur 22.
> **Règles** : on ne peut appeler que des fonctions écrites dans une question précédente. On utilise uniquement le type ci-dessous. On respecte les noms imposés.

```c
struct node {
  int label;
  struct node *left;
  struct node *right;
};
typedef struct node *link;
```

On dispose seulement de `link cons(int v, link g, link d)`, qui alloue un nœud et l'initialise.

---

## Exercice 1 : Arbres binaires [4 pt]

**1.A** (2 pt) Écrire une fonction récursive `int somme_niveau(link h, int k)` qui renvoie la somme des étiquettes des nœuds situés au niveau k (la racine est au niveau 0). Elle renvoie 0 s'il n'y a aucun nœud à ce niveau.

**1.B** (1 pt) Un arbre binaire est **strict** si chaque nœud a 0 ou 2 fils. Écrire `int est_strict(link h)` (l'arbre vide est strict).

**1.C** (1 pt) Montrer qu'un arbre binaire strict non vide à f feuilles a exactement f − 1 nœuds internes (nœuds à 2 fils).

## Exercice 2 : Tas binaire [4 pt]

**Dans cet exercice, la priorité est donnée au plus PETIT entier.**

**2.A** (1 pt) Rappeler la définition d'un tas binaire pour cette priorité.

**2.B** (2 pt) Le tas est stocké dans `t[1..n]`. Donner le contenu du tableau après les insertions successives, dans un tas vide, de : 42, 17, 30, 8, 25, 12, 5, 40, 3, 19.

**2.C** (1 pt) Donner le tableau après **deux** retraits successifs de l'élément prioritaire.

## Exercice 3 : ABR [9 pt]

**Dans cet exercice, la priorité est donnée au plus PETIT entier** : les petits à gauche.

**3.A** (1 pt) Rappeler la définition d'un ABR.

**3.B** (2 pt) Écrire `int compter_intervalle(link h, int a, int b)` qui renvoie le nombre d'étiquettes x telles que a ≤ x ≤ b. Elle ne doit **pas** visiter les sous-arbres dont on sait qu'ils ne contiennent aucune valeur de l'intervalle.

**3.C** (2 pt) Écrire une fonction **itérative** `link ancetre_commun(link h, int x, int y)`. On suppose que x et y sont des étiquettes de l'ABR pointé par h. La fonction renvoie le nœud le plus profond dont le sous-arbre contient à la fois x et y. Justifier que le coût est O(hauteur).

**3.D** (2 pt) Écrire `link miroir(link h)` qui échange, en place, les sous-arbres gauche et droit de **tous** les nœuds. Si h est un ABR (priorité au plus petit), qu'est-ce que `miroir(h)` ? Justifier.

**3.E** (2 pt) Écrire les rotations `rotate_left` et `rotate_right`. Expliquer en une phrase pourquoi une rotation préserve la propriété d'ABR.

## Exercice 4 : LLRBT [3 pt]

**Priorité au plus PETIT entier.**

**4.A** (1,5 pt) Partant d'un LLRBT vide, on insère successivement 10, 20, 30, 40, 50, 60, 70. Dessiner le LLRBT après l'insertion de 30, puis l'arbre final. Indiquer les liens rouges.

**4.B** (1,5 pt) Dans l'arbre final, on insère 35, puis 36. Pour chacune de ces deux insertions, donner la suite ordonnée des opérations élémentaires (accrochage, rotation gauche ou droite, changement de couleurs), en nommant le nœud concerné. Dessiner l'arbre final.

## Exercice 5 : Pointeurs de fonctions [2 pt]

**5.A** (1 pt) Écrire `void appliquer(link h, int (*f)(int))`, qui remplace chaque étiquette x par f(x). Donner un appel qui double toutes les étiquettes.

**5.B** (1 pt) Écrire la fonction de comparaison à passer à `qsort` pour trier un tableau d'`int` dans l'ordre **décroissant**. Donner l'appel à `qsort`.

---
---

# CORRIGÉ (ne regarde qu'après avoir composé !)

Tout le code ci-dessous a été compilé et testé sur 1000 arbres aléatoires.

## Ex. 1

**1.A**
```c
int somme_niveau(link h, int k) {
  if (h == NULL || k < 0) return 0;
  if (k == 0) return h->label;
  return somme_niveau(h->left, k - 1) + somme_niveau(h->right, k - 1);
}
```
Le niveau k de h correspond au niveau k − 1 de ses sous-arbres.

**1.B**
```c
int est_strict(link h) {
  if (h == NULL) return 1;
  if ((h->left == NULL) != (h->right == NULL)) return 0;   /* exactement un fils */
  return est_strict(h->left) && est_strict(h->right);
}
```

**1.C** Par récurrence forte sur le nombre de nœuds.
- Une feuille seule : f = 1, et il y a 0 = f − 1 interne ✓.
- Sinon, la racine a deux sous-arbres stricts non vides, avec f₁ et f₂ feuilles, donc (f₁ − 1) + (f₂ − 1) internes par hypothèse de récurrence. En comptant la racine : (f₁ − 1) + (f₂ − 1) + 1 = (f₁ + f₂) − 1 = f − 1 ✓.

## Ex. 2 (vérifié par programme)

**2.A** Arbre complet et tassé à gauche, et chaque étiquette est **≤** celles de ses fils (le minimum est à la racine).

**2.B** `t[1..10] = 3 5 8 17 19 30 12 42 40 25`

Étapes clés :
- 8 remonte au-dessus de 17 et 42 ;
- 12 passe au-dessus de 30 ;
- 5 remonte jusqu'à la racine ;
- 3 remonte en passant par 40, 17 et 5 ;
- 19 s'échange avec 25.

**2.C**
- 1ᵉʳ retrait (3) : le dernier (25) va en t[1] et descend. Résultat : `5 17 8 25 19 30 12 42 40`.
- 2ᵉ retrait (5) : 40 va en t[1] et descend. Résultat : `8 17 12 25 19 30 40 42`.

## Ex. 3

**3.A** Pour tout nœud x : toutes les étiquettes du sous-arbre gauche de x sont ≤ celle de x, et toutes celles du sous-arbre droit sont ≥ celle de x.

**3.B**
```c
int compter_intervalle(link h, int a, int b) {
  if (h == NULL) return 0;
  if (h->label < a) return compter_intervalle(h->right, a, b);  /* gauche : encore plus petit */
  if (h->label > b) return compter_intervalle(h->left, a, b);   /* droite : encore plus grand */
  return 1 + compter_intervalle(h->left, a, b) + compter_intervalle(h->right, a, b);
}
```

**3.C**
```c
link ancetre_commun(link h, int x, int y) {
  while (h != NULL) {
    if (x < h->label && y < h->label) h = h->left;        /* tous deux à gauche */
    else if (x > h->label && y > h->label) h = h->right;  /* tous deux à droite */
    else return h;                                        /* ils se séparent ici (ou l'un est h) */
  }
  return NULL;
}
```
On descend le long d'une **seule branche**, avec un nombre constant de comparaisons par nœud : O(hauteur).

**3.D**
```c
link miroir(link h) {
  if (h == NULL) return NULL;
  link tmp = h->left;
  h->left = miroir(h->right);
  h->right = miroir(tmp);
  return h;
}
```
`miroir(h)` est un **ABR pour la priorité au plus GRAND** (les grands à gauche). Par induction : les étiquettes ≥ x, qui étaient à droite, passent à gauche, et réciproquement. Ce n'est donc plus un ABR pour la priorité au plus petit, sauf cas particuliers (au plus un nœud, ou étiquettes toutes égales).

**3.E** Voir le cours, section 7.4. Une rotation **ne change pas l'ordre infixe** (A x B h C reste A x B h C), et un arbre binaire est un ABR si et seulement si son parcours infixe est trié.

## Ex. 4 (vérifié par programme)

**4.A**
- Après 10 et 20 : 20 est la racine, avec 10 rouge à gauche (rotation gauche de 10).
- Après 30 : changement de couleurs autour de 20, puis la racine est remise noire.
```
     20
    /  \
  10    30        (aucun lien rouge)
```
- Arbre final, après 70 (changement de couleurs autour de 60, puis autour de 40, racine remise noire) :
```
          40
       /      \
     20        60
    /  \      /  \
  10   30   50   70        (aucun lien rouge : un arbre 2-3 « parfait »)
```

**4.B**
- **35** : accrochage de 35 rouge à droite de 30 ; **rotation gauche de 30**. On obtient 35 avec 30 rouge à gauche.
- **36** : accrochage de 36 rouge à droite de 35 ; **changement de couleurs autour de 35** (35 devient rouge) ; **rotation gauche de 20**.

```
              40
          /        \
        35          60
       /  \        /  \
     20*   36     50   70
    /  \
  10    30
```
Seul lien rouge : 35 → 20. Chaque branche a 2 liens noirs ✓.

## Ex. 5

```c
void appliquer(link h, int (*f)(int)) {
  if (h == NULL) return;
  h->label = (*f)(h->label);
  appliquer(h->left, f);
  appliquer(h->right, f);
}
int double_int(int x) { return 2 * x; }
/* appel : appliquer(h, &double_int); */

int cmp_decroissant(const void *a, const void *b) {
  int x = *(const int *)a, y = *(const int *)b;
  return (x < y) - (x > y);         /* > 0 si x < y : x passe APRÈS y */
}
/* appel : qsort(tab, n, sizeof(int), &cmp_decroissant); */
```

> ⚠️ `return y - x;` marche « en pratique », mais peut déborder pour de très grands entiers. La forme `(x < y) - (x > y)` est sûre.
