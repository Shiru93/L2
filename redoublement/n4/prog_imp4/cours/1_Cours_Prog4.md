# Programmation impérative 4 : le cours expliqué

> Arbres binaires, tas, arbres binaires de recherche (ABR), arbres équilibrés (2-3-4, rouge-noir, LLRBT) et pointeurs de fonctions en C.
> Écrit à partir des CM de C. Tollu (2026), des TD 1 à 6, des TP 1 à 5, du TP noté et du partiel de mai 2026.

---

## 0. Ce qu'il faut savoir sur le module

- **Évaluation** : note = (EvC + 2 × Pa) / 3. L'EvC regroupe les TP notés et les devoirs ; Pa est un partiel écrit de 3 h.
- **Seconde chance** : un écrit de 2 h, qui remplace tout (pas de combinaison avec l'EvC).
- **Au partiel**, on ne peut appeler **que** des fonctions écrites dans une question précédente, et il faut respecter **exactement** les noms imposés. Les fonctions de la bibliothèque du TP ne sont donc pas disponibles, sauf si l'énoncé les rappelle.
- La structure imposée au partiel 2026 était :

```c
struct node {
  int label;            /* étiquette du nœud */
  struct node *left;    /* lien vers le sous-arbre gauche */
  struct node *right;   /* lien vers le sous-arbre droit */
};
typedef struct node *link;   /* un arbre = un lien vers sa racine */
```

---

## 1. Les arbres : le vocabulaire

### 1.1 Définitions

- **Arbre** (au sens des graphes) : graphe où, pour toute paire de sommets x et y, il existe **exactement un** chemin simple de x à y.
- **Arbre enraciné** : on distingue un sommet, la **racine**. On le dessine **en haut**.
- **Parent / enfants** : chaque sommet sauf la racine a exactement un parent. Les sommets juste en dessous d'un sommet sont ses enfants.
- **Feuille** : sommet sans enfant.
- **Sous-arbre enraciné en x** : x et tous ses descendants.
- **Niveau (couche)** : la racine est au niveau 0, ses enfants au niveau 1, etc.
- **Hauteur d'un sommet** : longueur (en **arêtes**) du chemin racine → sommet, c'est-à-dire son numéro de niveau.
- **Hauteur d'un arbre** : hauteur maximale de ses sommets. **Convention du cours : hauteur(arbre vide) = −1 et hauteur(un seul nœud) = 0.**
- **Taille** : nombre de nœuds (internes).
- **Largeur** : cardinal maximal d'un niveau.

### 1.2 Arbre binaire

Un **arbre binaire** est :
- soit **vide** (en C : le lien `NULL`) ;
- soit une **racine** reliée à un couple ordonné (sous-arbre gauche, sous-arbre droit), qui sont eux-mêmes des arbres binaires.

> ⚠️ Gauche et droite comptent : un nœud dont le seul fils est à gauche et un nœud dont le seul fils est à droite donnent **deux arbres différents**.

**Nœuds internes / externes** : on imagine des « faux » nœuds (externes) à la place de chaque `NULL`. Les vrais nœuds sont les internes.

### 1.3 Les propriétés à connaître (et savoir prouver par récurrence)

Pour un arbre binaire à **n nœuds internes** :

| Propriété | Énoncé |
|---|---|
| Nœuds externes | il y a **n + 1** nœuds externes (donc n + 1 liens `NULL`) |
| Liens | **2n** liens au total : n − 1 vers des nœuds internes, n + 1 vers des externes |
| Longueurs de chemin | LCE = LCI + 2n (LCE = somme des niveaux des externes, LCI = somme des niveaux des internes) |
| Hauteur minimale | **⌊log₂ n⌋** (arbre « rempli » niveau par niveau) |
| Hauteur maximale | **n − 1** (arbre « filiforme », une seule branche) |
| Feuilles | au minimum **1** (arbre filiforme), au maximum **⌈n/2⌉** |
| Nombre d'arbres à n nœuds | nombre de Catalan $C_n = \frac{1}{n+1}\binom{2n}{n}$ : 1, 1, 2, 5, 14, 42, 132… |

**Récurrence de Catalan** : $C_0 = 1$ et $C_{n+1} = \sum_{k=0}^{n} C_k\, C_{n-k}$.
*Pourquoi ?* On enlève la racine, il reste n nœuds : k vont à gauche, n − k à droite.

**Preuve type (n + 1 externes), par récurrence forte sur n** :
- n = 0 : l'arbre vide est un seul nœud externe, et 0 + 1 = 1. ✓
- n ≥ 1 : la racine a un sous-arbre gauche de taille k et un sous-arbre droit de taille n − 1 − k. Par hypothèse de récurrence, ils ont (k + 1) + (n − 1 − k + 1) = n + 1 externes. ✓

---

## 2. Arbres binaires en C

### 2.1 Les types (bibliothèque du TP)

```c
/* item.h : le type des étiquettes, et les macros pour les comparer */
typedef char item;
#define key(A) (A)
#define less(A, B) (key(A) < key(B))
#define eq(A, B) (!less(A, B) && !less(B, A))
#define exch(A, B) { item tmp = A; A = B; B = tmp; }

/* BT.h */
typedef struct binary_tree {
  item label;
  struct binary_tree *left;   /* NULL si pas de sous-arbre gauche */
  struct binary_tree *right;  /* NULL si pas de sous-arbre droit */
} *link;
```

> 💡 `item` et les macros servent à écrire du code **générique** : pour passer d'arbres de `char` à des arbres d'`int`, on ne modifie que `item.h`.

### 2.2 Construire et détruire

```c
link cons_binary_tree(item v, const link g, const link d) {
  link h = malloc(sizeof(*h));       /* allocation sur le tas */
  if (h == NULL) { perror("malloc"); exit(EXIT_FAILURE); }
  h->label = v;
  h->left = g;
  h->right = d;
  return h;
}

void delete_binary_tree(link *ph) {  /* on passe l'ADRESSE du lien */
  if (*ph == NULL) return;
  delete_binary_tree(&(*ph)->left);
  delete_binary_tree(&(*ph)->right);
  free(*ph);
  *ph = NULL;                         /* évite un pointeur pendant */
}
```

**Pourquoi `link *` pour `delete` ?** Pour pouvoir mettre le lien de l'appelant à `NULL` après le `free`. C'est un passage par adresse.

**Ordre de libération** : on libère les enfants **avant** le parent (parcours suffixe). Si on libérait d'abord le parent, `(*ph)->left` lirait de la mémoire déjà libérée.

### 2.3 Le schéma de toute fonction récursive sur un arbre

```c
TYPE f(link h) {
  if (h == NULL) return CAS_DE_BASE;          /* 1. arbre vide */
  TYPE g = f(h->left);                        /* 2. appel sur la gauche */
  TYPE d = f(h->right);                       /* 3. appel sur la droite */
  return COMBINER(h->label, g, d);            /* 4. combiner */
}
```

| Fonction | Cas vide | Combinaison |
|---|---|---|
| taille | 0 | 1 + g + d |
| hauteur | −1 | 1 + max(g, d) |
| nombre de feuilles | 0 | 1 si feuille, sinon g + d |
| nb d'étiquettes égales à v | 0 | (label == v) + g + d |
| somme des étiquettes | 0 | label + g + d |

```c
int size_binary_tree(const link h) {
  if (h == NULL) return 0;
  return 1 + size_binary_tree(h->left) + size_binary_tree(h->right);
}

int height_binary_tree(const link h) {
  if (h == NULL) return -1;
  int g = height_binary_tree(h->left), d = height_binary_tree(h->right);
  return 1 + (g > d ? g : d);
}

int count_leaves_binary_tree(const link h) {
  if (h == NULL) return 0;
  if (h->left == NULL && h->right == NULL) return 1;
  return count_leaves_binary_tree(h->left) + count_leaves_binary_tree(h->right);
}
```

> ⚠️ **Le maximum** sur un arbre non vide n'a pas de « cas vide » naturel. On part de l'étiquette de la racine et on ne descend que dans les sous-arbres non vides :

```c
#define max_item(A, B) (less(A, B) ? (B) : (A))
item max_binary_tree(const link h) {        /* h non vide */
  item v = h->label;
  if (h->left != NULL)  v = max_item(v, max_binary_tree(h->left));
  if (h->right != NULL) v = max_item(v, max_binary_tree(h->right));
  return v;
}
```

**Complexité** : chaque nœud est visité une fois, donc **Θ(n)**. Pour le compter proprement (question type du partiel), on écrit une récurrence : C(0) = 0 et C(n) = 1 + C(k) + C(n − 1 − k) pour un certain k. Par récurrence forte, C(n) = n.

---

## 3. Les parcours d'arbres

Exemple : l'arbre de `+*35*+426`.

```
            +
         /     \
        *       *
       / \     / \
      3   5   +   6
             / \
            4   2
```

| Parcours | Règle | Résultat |
|---|---|---|
| **Préfixe** (preorder) | racine, gauche, droite | `+ * 3 5 * + 4 2 6` |
| **Infixe** (inorder) | gauche, racine, droite | `3 * 5 + 4 + 2 * 6` |
| **Suffixe** (postorder) | gauche, droite, racine | `3 5 * 4 2 + 6 * +` |
| **Largeur** (level-order) | niveau par niveau, de gauche à droite | `+ * * 3 5 + 6 4 2` |

> 💡 **Le parcours infixe d'un ABR donne les étiquettes dans l'ordre croissant.** C'est la base du « tri par ABR » (TD6, TP5).

### 3.1 Version récursive, avec un pointeur de fonction `visit`

```c
void traverse_inorder_binary_tree(link h, void (*visit)(link)) {
  if (h == NULL) return;
  traverse_inorder_binary_tree(h->left, visit);
  (*visit)(h);
  traverse_inorder_binary_tree(h->right, visit);
}
```

Pour le préfixe, on déplace `(*visit)(h);` avant les appels. Pour le suffixe, on le met après.

### 3.2 Version itérative (« dérécursifiée ») : une PILE pour la profondeur

**Préfixe** : on empile la racine. Tant que la pile n'est pas vide, on dépile un nœud, on le visite, puis on empile **d'abord le fils droit, ensuite le fils gauche** (la pile est LIFO, donc le gauche ressort en premier).

```c
void traverse_preorder_it_BT(link h, void (*visit)(link)) {
  if (h == NULL) return;
  struct stack *st = init_stack(size_binary_tree(h) + 1);
  push_stack(st, h);
  while (!is_empty_stack(st)) {
    h = pop_stack(st);
    (*visit)(h);
    if (h->right != NULL) push_stack(st, h->right);   /* droite d'abord ! */
    if (h->left != NULL)  push_stack(st, h->left);
  }
  delete_stack(&st);
}
```

**Infixe itératif** (version la plus lisible) : on descend à gauche en empilant, puis on dépile, on visite, et on passe à droite.

```c
void traverse_inorder_it_BT(link h, void (*visit)(link)) {
  struct stack *st = init_stack(size_binary_tree(h) + 1);
  link x = h;
  while (x != NULL || !is_empty_stack(st)) {
    while (x != NULL) { push_stack(st, x); x = x->left; }  /* tout à gauche */
    x = pop_stack(st);
    (*visit)(x);
    x = x->right;
  }
  delete_stack(&st);
}
```

### 3.3 Parcours en largeur : une FILE

```c
void traverse_level_BT(link h, void (*visit)(link)) {
  if (h == NULL) return;
  struct queue *q = init_queue();
  enqueue(q, h);
  while (!is_empty_queue(q)) {
    h = dequeue(q);
    (*visit)(h);
    if (h->left != NULL)  enqueue(q, h->left);
    if (h->right != NULL) enqueue(q, h->right);
  }
  delete_queue(&q);
}
```

> 🧠 **À retenir** : profondeur = pile (LIFO) ; largeur = file (FIFO).

---

## 4. Pointeurs de fonctions (CM2)

### 4.1 L'idée

Une fonction est stockée en mémoire (dans le segment `.text`). Elle a donc une **adresse**, qu'on peut mettre dans une variable. Le **type** d'un pointeur de fonction est le **prototype** de la fonction pointée : type de retour + types des paramètres.

### 4.2 Syntaxe

```c
type_retour (*nom_ptr)(types_des_paramètres);
```

```c
void foo(int i, char *s) { printf("%s : %d\n", s, i); }

void (*p)(int, char *);   /* p pointe vers une fonction (int, char*) -> void */
p = &foo;                 /* le & est facultatif, mais conseillé */
(*p)(2, "Hello");         /* appel ; p(2, "Hello") marche aussi */
```

> ⚠️ **Les parenthèses autour de `*p` sont obligatoires.** `void *p(int)` déclare une **fonction** `p` qui renvoie un `void *`, pas un pointeur de fonction.

### 4.3 Les 3 usages

**a) En paramètre** (le plus fréquent : `visit`, comparateurs) :

```c
void appliquer(int n, void (*f)(int, char *)) { (*f)(n, "Hello"); }
appliquer(1, &foo);
```

**b) En valeur de retour** (syntaxe « entrelacée », illisible) :

```c
int (*choisir(int i))(char *);   /* choisir prend un int et renvoie un int (*)(char*) */
```

On utilise donc **toujours un `typedef`** :

```c
typedef int (*t_ptr_fct)(char *);
t_ptr_fct choisir(int i);
```

**c) Tableau de pointeurs de fonctions** (la « machine à calculer » du CM2) :

```c
int add(int a, int b) { return a + b; }
int sub(int a, int b) { return a - b; }
int (*ops[2])(int, int) = { &add, &sub };
printf("%d\n", (*ops[1])(7, 3));   /* 4 */
```

Toutes les fonctions du tableau ont **le même prototype**.

### 4.4 `qsort` et les pointeurs génériques `void *`

```c
void qsort(void *base, size_t nmemb, size_t size,
           int (*compar)(const void *, const void *));

int cmp_int(const void *a, const void *b) {
  int x = *(const int *)a, y = *(const int *)b;   /* on convertit avant de déréférencer */
  return (x > y) - (x < y);                        /* < 0, 0 ou > 0 */
}
qsort(t, n, sizeof(int), &cmp_int);
```

> ⚠️ On ne peut **pas déréférencer** un `void *` : sans type cible, le compilateur ne connaît pas la taille à lire. Il faut d'abord le **convertir**.

---

## 5. Application : expressions arithmétiques (TD2, TD3, TP2, TP3)

Les expressions préfixes sur les chiffres 0 à 9, avec `+` et `*`, sont définies par induction :
- un chiffre est une expression ;
- si e et f sont des expressions, alors `+ef` et `*ef` aussi.

**Valeur** (par induction) : val(x) = x pour un chiffre ; val(+ef) = val(e) + val(f) ; val(*ef) = val(e) × val(f).

### 5.1 Parser : chaîne → arbre syntaxique

L'astuce : une fonction auxiliaire qui reçoit **l'adresse du curseur** dans la chaîne (`const char **`), pour que chaque appel récursif fasse avancer la lecture.

```c
static link parse_rec(const char **s) {
  char c = **s;           /* caractère courant */
  (*s)++;                 /* on avance le curseur */
  if (c >= '0' && c <= '9')
    return cons_binary_tree(c, NULL, NULL);       /* chiffre = feuille */
  link g = parse_rec(s);                          /* 1er opérande */
  link d = parse_rec(s);                          /* 2e opérande */
  return cons_binary_tree(c, g, d);               /* opérateur = nœud interne */
}

link parse_expr(const char *e) { return parse_rec(&e); }
```

### 5.2 Évaluer l'arbre

```c
int eval_tree(link h) {
  if (h->left == NULL) return h->label - '0';     /* feuille : '7' - '0' == 7 */
  int a = eval_tree(h->left), b = eval_tree(h->right);
  return h->label == '+' ? a + b : a * b;
}
```

### 5.3 Arbre → chaîne préfixe

La chaîne a exactement autant de caractères que l'arbre a de nœuds (+1 pour `'\0'`).

```c
static void fill_prefix(link h, char *buf, int *i) {
  if (h == NULL) return;
  buf[(*i)++] = h->label;
  fill_prefix(h->left, buf, i);
  fill_prefix(h->right, buf, i);
}
char *tree_to_expr(link h) {
  int i = 0;
  char *buf = malloc(size_binary_tree(h) + 1);
  fill_prefix(h, buf, &i);
  buf[i] = '\0';
  return buf;
}
```

### 5.4 Arbre → chaîne infixe parenthésée

Longueur : une feuille fait 1 caractère ; un nœud interne fait `(` + gauche + op + droite + `)`, soit 3 + gauche + droite.

```c
static int infix_len(link h) {
  if (h->left == NULL) return 1;
  return 3 + infix_len(h->left) + infix_len(h->right);
}
static void fill_infix(link h, char *buf, int *i) {
  if (h->left == NULL) { buf[(*i)++] = h->label; return; }
  buf[(*i)++] = '(';
  fill_infix(h->left, buf, i);
  buf[(*i)++] = h->label;
  fill_infix(h->right, buf, i);
  buf[(*i)++] = ')';
}
char *tree_to_infix(link h) {
  int i = 0;
  char *buf = malloc(infix_len(h) + 1);
  fill_infix(h, buf, &i);
  buf[i] = '\0';
  return buf;
}
/* "+*35*+426"  ->  "((3*5)+((4+2)*6))" */
```

---

## 6. Files de priorité et tas (CM3, CM4, TD3, TP3)

### 6.1 File de priorité (type abstrait)

Opérations : initialiser, tester si vide, **insérer**, **retirer l'élément de plus haute priorité**.

### 6.2 Tas binaire : définition (à réciter)

Un arbre binaire T est un **tas** (pour la priorité donnée au plus grand) si :
1. **Forme** : T est **complet et tassé à gauche** : tous les niveaux sont pleins, sauf peut-être le dernier, qui est rempli **de gauche à droite**.
2. **Ordre** : l'étiquette de chaque nœud est **≥** celles de ses fils.

Donc **la racine contient le maximum**. Attention : un tas n'est **pas** un ABR, et ses frères ne sont pas ordonnés entre eux.

### 6.3 Représentation dans un tableau (indices à partir de 1)

```
  indice :  1   2   3   4   5   6   7
  t      : 88  71  77  50  58  67  15 ...
```

| Relation | Indice |
|---|---|
| fils gauche de i | 2i |
| fils droit de i | 2i + 1 |
| père de i | i / 2 (division entière) |
| nœuds ayant au moins un fils | 1 … ⌊n/2⌋ |

Au partiel 2026, la taille était stockée dans `t[0]`.

### 6.4 Les deux fonctions de réparation

```c
/* La priorité de t[k] a AUGMENTÉ : on le fait REMONTER */
void fix_up(item t[], int k) {
  while (k > 1 && less(t[k/2], t[k])) {   /* père plus petit que moi */
    exch(t[k], t[k/2]);
    k = k / 2;
  }
}

/* La priorité de t[k] a DIMINUÉ : on le fait DESCENDRE (n = taille du tas) */
void fix_down(item t[], int k, int n) {
  while (2*k <= n) {                       /* tant que k a au moins un fils */
    int j = 2*k;                           /* fils gauche */
    if (j < n && less(t[j], t[j+1])) j++;  /* on prend le PLUS GRAND des deux fils */
    if (!less(t[k], t[j])) break;          /* déjà bien placé */
    exch(t[k], t[j]);
    k = j;
  }
}
```

- **Insertion** : on place l'élément en `t[n+1]`, puis `fix_up`. Coût **O(log n)**.
- **Retrait du max** : on échange `t[1]` et `t[n]`, on décrémente n, puis `fix_down(t, 1, n)`. Coût **O(log n)**.

> 💡 Le cours du CM4 écrit ces fonctions avec un pointeur de fonction `prior(a, b)` (vrai si a est prioritaire sur b), pour choisir la priorité (plus grand ou plus petit) sans réécrire le code. C'est exactement l'intérêt des pointeurs de fonctions.

### 6.5 Exemple du partiel 2026 (à refaire à la main)

Insertions successives dans un tas-max vide : 33, 77, 43, 71, 36, 88, 12, 11, 6, 9, 58, 0, 67, 0, 15, 50.

Résultat (`t[0]` = taille) :

```
t : 16 | 88 71 77 50 58 67 15 33 6 9 36 0 43 0 12 11
```

Méthode : pour chaque valeur, l'écrire à la fin, puis la comparer à son père (indice i/2) et l'échanger tant qu'elle est plus grande.

### 6.6 Tri par tas (heapsort)

1. **Construire** le tas dans le tableau lui-même : `fix_up` sur chaque élément, de gauche à droite. Coût O(n log n).
2. **Trier** : on échange le max (`t[1]`) avec le dernier élément, on réduit la taille, puis `fix_down`. On répète. Coût O(n log n).

> 💡 Pour trier dans l'ordre **croissant**, on utilise un **tas-max** : le max part à la fin, le suivant juste avant, etc. C'est le « choix crucial de la priorité » mentionné au TD3.

**Tri d'un segment `t[l..r]`** (indices C à partir de 0) : on « décale » avec une macro, de sorte que l'indice de tas k (1 ≤ k ≤ n) corresponde à `t[l + k - 1]`.

```c
#define T(k) t[l + (k) - 1]
#define SWAP(a, b) { int tmp_ = a; a = b; b = tmp_; }

void fix_up_seg(int *t, int l, int k) {
  while (k > 1 && T(k/2) < T(k)) { SWAP(T(k/2), T(k)); k = k/2; }
}
void fix_down_seg(int *t, int l, int k, int n) {
  while (2*k <= n) {
    int j = 2*k;
    if (j < n && T(j+1) > T(j)) j++;
    if (T(k) >= T(j)) break;
    SWAP(T(k), T(j));
    k = j;
  }
}
void heap_sort(int *t, int l, int r) {
  int n = r - l + 1;
  for (int k = 2; k <= n; k++) fix_up_seg(t, l, k);   /* étape 1 : construction */
  while (n > 1) {                                       /* étape 2 : tri */
    SWAP(T(1), T(n));
    n--;
    fix_down_seg(t, l, 1, n);
  }
}
```

### 6.7 Tester si un tableau est un tas (partiel 2026)

Il suffit de vérifier la propriété d'ordre pour chaque nœud qui a un fils (i de 1 à ⌊n/2⌋). La forme est automatique dans un tableau.

```c
int test_tas(int *t, int n) {
  for (int i = 1; 2*i <= n; ++i) {
    if (t[i] < t[2*i]) return 0;
    if (2*i + 1 <= n && t[i] < t[2*i + 1]) return 0;
  }
  return 1;
}
```

| Opération sur un tas de taille n | Coût |
|---|---|
| test vide | O(1) |
| insertion | O(log n) |
| retrait du max | O(log n) |
| construction par insertions | O(n log n) |

---

## 7. Tables de symboles et arbres binaires de recherche (CM4, CM5, CM6, TD4, TD5, TP4)

### 7.1 Table de symboles

Opérations : insérer, chercher par clé, supprimer, **sélectionner le k-ième** élément, tout parcourir dans l'ordre.

| Structure (pire cas) | Insérer | Chercher | Sélectionner |
|---|---|---|---|
| tableau non trié | O(1) | O(n) | O(n log n) |
| tableau trié | O(n) | O(log n) (dichotomie) | O(1) |
| liste non triée | O(1) | O(n) | O(n log n) |
| liste triée | O(n) | O(n) | O(n) |

Les ABR visent le meilleur des deux mondes.

### 7.2 Définition d'un ABR (à réciter)

Un arbre binaire est un **ABR** si, **pour tout nœud** x :
- toutes les étiquettes du sous-arbre **gauche** de x sont **≤** celle de x ;
- toutes les étiquettes du sous-arbre **droit** de x sont **≥** celle de x.

**Définition récursive équivalente** : T est un ABR si T est vide, **ou** si ses deux sous-arbres sont des ABR et que toutes les étiquettes de gauche sont ≤ racine ≤ toutes celles de droite.

> ⚠️ **PIÈGE n° 1** : vérifier seulement `gauche->label ≤ racine ≤ droite->label` (les fils directs) **ne suffit pas**. Il faut une condition sur **tout** le sous-arbre.

> ⚠️ **PIÈGE n° 2 : « priorité au plus grand »**. Au partiel 2026, l'énoncé disait « la priorité est donnée au plus GRAND entier ». Dans un ABR, cela veut dire que les **plus prioritaires vont à gauche**, donc les **grands à gauche** et les petits à droite. Tout est inversé par rapport à l'habitude. Avec la bibliothèque du TP, c'est la macro `less` qui fixe l'ordre. **Lis toujours l'avertissement de chaque exercice.**

### 7.3 Recherche, insertion en feuille, sélection

```c
link search_BST(link h, item v) {
  if (h == NULL) return NULL;
  if (eq(v, h->label)) return h;
  if (less(v, h->label)) return search_BST(h->left, v);
  return search_BST(h->right, v);
}

link insert_BST(link h, item v) {                 /* insertion comme FEUILLE */
  if (h == NULL) return cons_binary_tree(v, NULL, NULL);
  if (less(v, h->label)) h->left = insert_BST(h->left, v);
  else                   h->right = insert_BST(h->right, v);
  return h;                                        /* on renvoie la racine ! */
}
```

> 💡 **Le motif `h->left = f(h->left, …); return h;`** est LE motif des ABR en C. La fonction renvoie la nouvelle racine du sous-arbre, et le parent se raccroche dessus. On l'utilise pour l'insertion, la suppression, la partition…

**Insertion itérative en feuille** (sans pile) : on garde le **père** `p`.

```c
link insert_BST_it(link h, item v) {
  if (h == NULL) return cons_binary_tree(v, NULL, NULL);
  link p, x = h;
  while (x != NULL) { p = x; x = less(v, x->label) ? x->left : x->right; }
  x = cons_binary_tree(v, NULL, NULL);
  if (less(v, p->label)) p->left = x; else p->right = x;
  return h;
}
```

**Sélection du k-ième (rang k, en commençant à 0)** : soit t la taille du sous-arbre gauche.
- Si t > k, le k-ième est à gauche.
- Si t < k, c'est le (k − t − 1)-ième de droite.
- Si t == k, c'est la racine.

```c
link select_BST(link h, int k) {
  if (h == NULL) return NULL;
  int t = size_binary_tree(h->left);
  if (t > k) return select_BST(h->left, k);
  if (t < k) return select_BST(h->right, k - t - 1);
  return h;
}
```

### 7.4 Rotations (à savoir écrire les yeux fermés)

```
      rotation DROITE de h                 rotation GAUCHE de h
         h            x                       h                x
        / \          / \                     / \              / \
       x   C   ==>  A   h                   A   x     ==>    h   C
      / \              / \                     / \          / \
     A   B            B   C                   B   C        A   B
```

```c
link rotate_right(link h) {
  link x = h->left;
  h->left = x->right;   /* B change de parent */
  x->right = h;
  return x;             /* x est la nouvelle racine */
}
link rotate_left(link h) {
  link x = h->right;
  h->right = x->left;
  x->left = h;
  return x;
}
```

Une rotation **préserve la propriété d'ABR** (l'ordre infixe A, x, B, h, C reste le même) et coûte **O(1)**.

### 7.5 Insertion à la racine

On insère récursivement dans le bon sous-arbre, puis une rotation fait **remonter** le nouveau nœud d'un cran. À la fin, il est à la racine.

```c
link insert_BST_root(link h, item v) {
  if (h == NULL) return cons_binary_tree(v, NULL, NULL);
  if (less(v, h->label)) { h->left = insert_BST_root(h->left, v);   h = rotate_right(h); }
  else                   { h->right = insert_BST_root(h->right, v); h = rotate_left(h); }
  return h;
}
```

Version **dérécursifiée avec une pile** (TD4 ex. 1, TP4, TP noté) : on empile le chemin en descendant, puis on « remonte » en dépilant et en faisant la rotation à chaque niveau.

```c
link insert_BST_root_it(link h, item v) {
  if (h == NULL) return cons_binary_tree(v, NULL, NULL);
  struct stack *st = init_stack(size_binary_tree(h) + 1);
  link x = h;
  while (x != NULL) {                       /* descente : on mémorise le chemin */
    push_stack(st, x);
    x = less(v, x->label) ? x->left : x->right;
  }
  x = cons_binary_tree(v, NULL, NULL);      /* x = racine du sous-arbre déjà traité */
  while (!is_empty_stack(st)) {             /* remontée */
    link p = pop_stack(st);
    if (less(v, p->label)) { p->left = x;  x = rotate_right(p); }
    else                   { p->right = x; x = rotate_left(p); }
  }
  delete_stack(&st);
  return x;
}
```

> 🧠 **Méthode générale de dérécursification** : ce que la récursion fait **après** l'appel récursif (ici `h->left = …; rotate`), on le fait en **dépilant**. La pile remplace la pile d'appels du programme.

### 7.6 Partition : faire remonter le k-ième à la racine (TD4 ex. 2a)

C'est `select_BST`, mais avec une **rotation après chaque appel**, comme dans l'insertion à la racine.

```c
link partition_BST(link h, int k) {
  if (h == NULL) return NULL;
  int t = size_binary_tree(h->left);
  if (t > k)      { h->left = partition_BST(h->left, k);          h = rotate_right(h); }
  else if (t < k) { h->right = partition_BST(h->right, k - t - 1); h = rotate_left(h); }
  return h;
}
```

**Résultat** : la racine est l'élément de rang k et le sous-arbre gauche a **exactement k nœuds**. C'est encore un ABR, car on n'a fait que des rotations.

### 7.7 Rééquilibrage (TD4 ex. 2b)

On partitionne autour du **rang médian**, puis on recommence récursivement à gauche et à droite.

```c
link balance_BST(link h) {
  int n = size_binary_tree(h);
  if (n < 2) return h;
  h = partition_BST(h, n / 2);
  h->left = balance_BST(h->left);
  h->right = balance_BST(h->right);
  return h;
}
```

Le résultat a une hauteur ⌊log₂ n⌋ (vérifié par test). C'est un ABR, car on n'utilise que des rotations.

### 7.8 Suppression d'un nœud (TD4 ex. 3, partiel 2026)

**Idée** : on cherche le nœud, puis on le **remplace par la fusion** de ses deux sous-arbres. Comme tout ce qui est à gauche est ≤ tout ce qui est à droite, la fusion est facile : on fait remonter le **minimum de droite** à la racine du sous-arbre droit (`partition_BST(d, 0)`). Ce minimum n'a alors plus de fils gauche, et on y accroche le sous-arbre gauche.

```c
static link join_LR(link g, link d) {   /* tout g <= tout d */
  if (d == NULL) return g;
  d = partition_BST(d, 0);              /* min de d à la racine : d->left == NULL */
  d->left = g;
  return d;
}

link delete_node_BST(link h, item v) {
  if (h == NULL) return NULL;           /* v absent : rien à faire */
  item w = h->label;
  if (less(v, w))      h->left = delete_node_BST(h->left, v);
  else if (less(w, v)) h->right = delete_node_BST(h->right, v);
  else {
    link x = h;
    h = join_LR(h->left, h->right);
    free(x);                            /* ne pas oublier ! */
  }
  return h;
}
```

**Version du partiel 2026 (sans partition, en O(hauteur))** : pour fusionner g et d avec « tout g ≥ tout d » (priorité au plus grand), on accroche g comme sous-arbre **gauche du nœud le plus à gauche** de d.

```c
link fusion_ABR(link h, link k) {     /* toute étiquette de h >= toute étiquette de k */
  if (!h) return k;
  if (!k) return h;
  k->left = fusion_ABR(h, k->left);   /* on descend tout à gauche dans k */
  return k;
}
```

> ⚠️ Cette fusion ne parcourt qu'**une branche** de k, donc elle coûte O(hauteur de k). Mais elle peut **déséquilibrer** l'arbre.

### 7.9 Fusion générale de deux ABR quelconques (TD5 ex. 1, TP noté)

On insère la racine de a **à la racine** de b, ce qui coupe b en « plus petits » (à gauche) et « plus grands » (à droite). Puis on fusionne récursivement à gauche et à droite.

```c
link join_BST(link a, link b) {
  if (b == NULL) return a;
  if (a == NULL) return b;
  b = insert_BST_root(b, a->label);     /* alloue 1 nœud */
  b->left = join_BST(a->left, b->left);
  b->right = join_BST(a->right, b->right);
  free(a);                              /* libère 1 nœud : bilan mémoire nul */
  return b;
}
```

Pire cas : **Θ(nm)** comparaisons, car chaque insertion à la racine peut coûter la hauteur de l'autre arbre.

### 7.10 Vérifier qu'un arbre est un ABR (partiel 2026, ex. 3D et 3E)

La bonne méthode : passer des **bornes** qui se resserrent en descendant. Un pointeur `NULL` représente l'infini.

```c
/* priorité au plus GRAND : a = borne sup (NULL = +inf), b = borne inf (NULL = -inf) */
int test_bornes_ABR(link h, int *a, int *b) {
  if (!h) return 1;
  if ((a && h->label > *a) || (b && h->label < *b)) return 0;
  return test_bornes_ABR(h->left, a, &(h->label))     /* à gauche : entre label et a */
      && test_bornes_ABR(h->right, &(h->label), b);   /* à droite : entre b et label */
}
int test_ABR(link h) { return test_bornes_ABR(h, NULL, NULL); }
```

### 7.11 Complexités des ABR

| | Insérer | Chercher | Sélectionner |
|---|---|---|---|
| ABR, pire cas | O(n) | O(n) | O(n) |
| ABR, cas moyen | O(log n) | O(log n) | O(log n) |

**Pire cas** : données déjà triées (ou triées à l'envers), beaucoup de doublons, alternance petit/grand. L'arbre devient **filiforme** : construction en Ω(n²) et recherche en Ω(n).

---

## 8. Arbres équilibrés (CM6, CM7, TD5, TD6, TP5)

### 8.1 Arbre équilibré

Un arbre binaire est **équilibré** si deux branches (chemins racine → feuille) quelconques diffèrent en longueur d'au plus 1. Il garantit au plus ⌊log₂ n⌋ + 1 comparaisons par recherche, mais il est cher à maintenir lors des insertions et suppressions.

**Stratégie** : se contenter d'arbres « presque équilibrés », par exemple de hauteur ≤ 2 log₂ n.

### 8.2 ABR randomisés et splay trees (culture)

- **Randomisé** : lors d'une insertion dans un arbre à n nœuds, on insère à la racine avec probabilité 1/(n+1), sinon on descend. Construction en ~2n ln n comparaisons, quel que soit l'ordre d'arrivée des clés.
- **Splay** : insertion à la racine avec des **doubles rotations**. Si les deux liens vers le petit-fils vont dans le même sens, on fait d'abord la rotation **du haut**. Une suite de m opérations sur n nœuds coûte O((n + m) log(n + m)) (analyse **amortie**).
- **Défaut** : une opération isolée peut encore coûter Ω(n).

### 8.3 Arbres 2-3-4

Trois sortes de nœuds :
- **2-nœud** : 1 clé, 2 liens ;
- **3-nœud** : 2 clés, 3 liens (plus petites / entre les deux / plus grandes) ;
- **4-nœud** : 3 clés, 4 liens.

**Équilibré** = toutes les feuilles sont à la **même distance** de la racine.

**Recherche** : on compare aux clés du nœud et on suit le bon lien. Au plus log₂ n + 1 nœuds visités.

**Insertion** : on **éclate les 4-nœuds en descendant**. Chaque 4-nœud rencontré envoie sa clé du milieu à son père et devient deux 2-nœuds. Ensuite, la feuille atteinte est un 2- ou un 3-nœud, et on y ajoute la clé. Seul l'éclatement de la **racine** fait grandir la hauteur, de 1.

> Un arbre **2-3** est un 2-3-4 sans 4-nœuds.

### 8.4 Arbres rouge-noir

On représente un 2-3-4 par un ABR **ordinaire**, avec **un bit de couleur** par nœud :
- un lien **rouge** relie des clés d'un **même** 3- ou 4-nœud ;
- un lien **noir** est un vrai lien de l'arbre 2-3-4.

La couleur d'un lien est stockée dans le nœud qui le **reçoit** (champ `red`). Les liens `NULL` comptent comme **noirs**.

```c
struct RB_tree { item label; struct RB_tree *left, *right; int red; };
```

**Arbre rouge-noir** : ABR où chaque nœud est rouge ou noir et où l'on n'a **jamais deux rouges consécutifs** sur une branche.
**Équilibré** : toutes les branches ont le **même nombre de liens noirs**.

### 8.5 LLRBT (left-leaning red-black tree) : la définition à réciter

Un **LLRBT** est un arbre rouge-noir tel que :
1. c'est un **ABR** ;
2. toutes les branches ont le **même nombre de liens noirs** ;
3. il n'y a **jamais deux liens rouges consécutifs** sur une branche (un nœud a au plus un lien rouge, entrant ou sortant) ;
4. tout lien rouge va vers un **fils gauche** (« penche à gauche »).

Les LLRBT sont en **bijection avec les arbres 2-3**. Un lien rouge `X → Y` (Y fils gauche de X) représente le 3-nœud {Y, X}.

**Pour dessiner le 2-3 correspondant** : on « écrase » chaque lien rouge, en fusionnant le nœud et son fils gauche rouge.

### 8.6 Insertion dans un LLRBT : l'algorithme

1. Insertion ABR ordinaire. Le nouveau nœud est **rouge**.
2. En **remontant** vers la racine, on applique à chaque nœud h, **dans cet ordre** :
   - **Cas 3** : fils droit rouge et fils gauche noir → **rotation gauche** de h.
   - **Cas 2** : fils gauche rouge **et** petit-fils gauche-gauche rouge → **rotation droite** de h.
   - **Cas 1** : deux fils rouges → **changement de couleurs** (h devient rouge, ses fils noirs).
3. À la fin, la racine est remise **noire**.

```c
int is_red(link h) { return h != NULL && h->red; }   /* NULL = noir */

link rotate_left_RB(link h) {
  link x = h->right; h->right = x->left; x->left = h;
  x->red = h->red; h->red = 1;            /* x prend la couleur de h, h devient rouge */
  return x;
}
link rotate_right_RB(link h) {
  link x = h->left; h->left = x->right; x->right = h;
  x->red = h->red; h->red = 1;
  return x;
}
void flip_colors(link h) { h->red = !h->red; h->left->red = !h->left->red; h->right->red = !h->right->red; }

link insert_LLRB(link h, item v) {
  if (h == NULL) return cons_RB(v, NULL, NULL, 1);       /* nouveau nœud rouge */
  if (less(v, h->label)) h->left = insert_LLRB(h->left, v);
  else                   h->right = insert_LLRB(h->right, v);
  if (is_red(h->right) && !is_red(h->left))     h = rotate_left_RB(h);   /* cas 3 */
  if (is_red(h->left) && is_red(h->left->left)) h = rotate_right_RB(h);  /* cas 2 */
  if (is_red(h->left) && is_red(h->right))      flip_colors(h);          /* cas 1 */
  return h;
}
/* appel : root = insert_LLRB(root, v); root->red = 0; */
```

### 8.7 L'exemple du partiel 2026 (vérifié par programme)

LLRBT initial (liens rouges : 10→4, 8→6, 24→18, 22→20, 28→26) :

```
                14
          /            \
        10              24
       /  \           /    \
     4*    12       18*     28
    /  \           /  \     /
   2    8        16    22  26*
       /              /
      6*            20*
```

(`*` = le lien qui arrive à ce nœud est rouge.)

**Insertion de 23**, les 6 opérations dans l'ordre :
1. accrochage de 23 comme fils **droit rouge** de 22 ;
2. 22 a deux fils rouges (20, 23) → **changement de couleurs** autour de 22 (22 devient rouge) ;
3. en 18 : fils droit 22 rouge, fils gauche 16 noir → **rotation gauche** de 18 ;
4. en 24 : fils gauche 22 rouge et petit-fils 18 rouge → **rotation droite** de 24 ;
5. 22 a deux fils rouges (18, 24) → **changement de couleurs** autour de 22 ;
6. en 14 : fils droit 22 rouge, fils gauche 10 noir → **rotation gauche** de 14.

Résultat (liens rouges : 10→4, 8→6, 22→14, 28→26) :

```
                    22
              /            \
           14*              24
          /   \           /    \
        10     18       23      28
       /  \    / \              /
     4*   12  16  20          26*
    /  \
   2    8
       /
      6*
```

### 8.8 Complexité des rouge-noir

Une insertion dans un arbre rouge-noir à n nœuds fait au plus **2 log₂ n + 2** comparaisons. Insertion et recherche sont en **O(log n) dans le pire cas**.

**Conséquence (TD6, TP5)** : le **tri par LLRBT** (n insertions puis un parcours infixe) coûte **O(n log n)**. Avec un ABR ordinaire, il coûte **O(n²)** dans le pire cas (tableau déjà trié).

---

## 9. Compilation séparée et Makefile (TP)

```make
CC = gcc
CFLAGS = -Wall -pedantic -std=c99 -Wfatal-errors

main_bst: main_bst.o bst.o binary_tree.o stack_link.o queue_link.o
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o main_bst
```

- `gcc -c fichier.c` produit le **fichier objet** `fichier.o` (compilation sans édition de liens).
- Les fichiers `.h` contiennent les **déclarations** (prototypes, types). On les protège par `#ifndef X_H / #define X_H / #endif`.
- **Toujours** libérer la mémoire (`delete_binary_tree`, `delete_stack`, `free`) avant la fin du programme. Au TP noté, c'est noté.
- Nombres pseudo-aléatoires : `srand(time(NULL));` puis `'A' + rand() % 26` pour une lettre majuscule.
