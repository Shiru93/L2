# Prog4 : exercices corrigés et expliqués (TD 1 à 6, TP noté, partiel 2026)

> Tout le code C de ce fichier a été **compilé et testé** (gcc `-Wall -std=c99` + AddressSanitizer) avec la bibliothèque du TP4. Les simulations de LLRBT ont été vérifiées par programme.
> Conseil : cache la correction, cherche 10 minutes, puis compare.

---

## TD1 : dénombrement et premières fonctions récursives

### Ex. 1a–b : nombres de Catalan

**Valeurs** : C₀ = 1, C₁ = 1, C₂ = 2, C₃ = 5, C₄ = 14.

Pour n = 3, les 5 arbres sont : les 4 « filiformes » (gauche-gauche, gauche-droite, droite-gauche, droite-droite) et l'arbre « complet » (une racine et deux fils).

**Récurrence** : C₀ = 1 et, pour n ≥ 0, $C_{n+1} = \sum_{k=0}^{n} C_k\,C_{n-k}$.
*Justification* : un arbre à n + 1 nœuds, c'est une racine, plus k nœuds à gauche et n − k à droite, pour k de 0 à n. Les deux sous-arbres se choisissent indépendamment, d'où le produit.

Vérification : C₃ = C₀C₂ + C₁C₁ + C₂C₀ = 2 + 1 + 2 = 5 ✓ ; C₄ = 5 + 2 + 2 + 5 = 14 ✓.

### Ex. 1c : hauteur min et max d'un arbre de taille n ≥ 1

- **Maximum : n − 1.** L'arbre filiforme a un nœud par niveau, et on ne peut pas faire plus, car chaque niveau contient au moins un nœud.
- **Minimum : ⌊log₂ n⌋.** On remplit chaque niveau au maximum : les niveaux 0 à h − 1 contiennent au plus 1 + 2 + … + 2^{h−1} = 2^h − 1 nœuds. Si 2^h ≤ n < 2^{h+1}, il faut au moins h + 1 niveaux, donc une hauteur ≥ h = ⌊log₂ n⌋, et l'arbre « tassé » atteint cette valeur.

### Ex. 1d : nombre de feuilles min et max

- **Minimum : 1** (arbre filiforme).
- **Maximum : ⌈n/2⌉.** Idée de la preuve par récurrence : un arbre qui a le maximum de feuilles peut se construire en ajoutant deux feuilles sous une même feuille, ce qui fait gagner +1 feuille pour +2 nœuds. On part de 1 nœud (n impair) ou de 2 nœuds (n pair).

### Ex. 2a : maximum des étiquettes (arbre non vide)

```c
#define max_item(A, B) (less(A, B) ? (B) : (A))
item max_binary_tree(const link tree) {
  item v = tree->label;
  if (tree->left != NULL)  v = max_item(v, max_binary_tree(tree->left));
  if (tree->right != NULL) v = max_item(v, max_binary_tree(tree->right));
  return v;
}
```

> Pourquoi ne pas écrire `if (tree == NULL) return ???` ? Parce qu'il n'existe pas d'`item` « −∞ » générique. On ne descend donc que dans les sous-arbres **non vides**.

### Ex. 2b : nombre de feuilles

```c
int count_leaves_binary_tree(const link tree) {
  if (NULL == tree) return 0;
  if (NULL == tree->left && NULL == tree->right) return 1;
  return count_leaves_binary_tree(tree->left) + count_leaves_binary_tree(tree->right);
}
```

---

## TD2 / TD3 : expressions arithmétiques préfixes

### a) Valeur, définie par induction

- val(x) = x pour un chiffre x ;
- val(+ e f) = val(e) + val(f) ;
- val(∗ e f) = val(e) × val(f).

Exemple : val(`+*35*+426`) = (3 × 5) + ((4 + 2) × 6) = 15 + 36 = **51**.

### b) `parse_expr`

L'idée clé : la fonction récursive lit **une** sous-expression et **avance** un curseur partagé. On passe donc l'adresse du curseur (`const char **`).

```c
static link parse_rec(const char **s) {
  char c = **s;
  (*s)++;
  if (c >= '0' && c <= '9') return cons_binary_tree(c, NULL, NULL);
  link g = parse_rec(s);
  link d = parse_rec(s);
  return cons_binary_tree(c, g, d);
}
link parse_expr(const char *e) { return parse_rec(&e); }
```

> **Pourquoi ça marche ?** Une expression préfixe se lit sans ambiguïté : si on lit un opérateur, on sait qu'il faut lire exactement deux sous-expressions après lui. C'est aussi pour cela que les constantes sont limitées à un chiffre : sans séparateur, « 12 » serait ambigu.

### c) `eval_tree`

```c
int eval_tree(link h) {
  if (h->left == NULL) return h->label - '0';
  int a = eval_tree(h->left), b = eval_tree(h->right);
  return h->label == '+' ? a + b : a * b;
}
```

### d) `tree_to_expr` (préfixe) et e) `tree_to_infix` (TD3)

Voir le cours, section 5.3 et 5.4. Résultat testé : `+*35*+426` → `((3*5)+((4+2)*6))`.

**Point clé** : calculer la **taille exacte** avant le `malloc`.
- préfixe : `size_binary_tree(h) + 1` ;
- infixe : f(feuille) = 1, f(nœud) = 3 + f(g) + f(d), plus 1 pour `'\0'`.

### Bonus : évaluer **sans** construire l'arbre

Même squelette que le parsing, mais on renvoie un entier au lieu d'un arbre.

```c
static int eval_rec(const char **s) {
  char c = **s;
  (*s)++;
  if (c >= '0' && c <= '9') return c - '0';
  int a = eval_rec(s), b = eval_rec(s);
  return c == '+' ? a + b : a * b;
}
int eval_expr(const char *e) { return eval_rec(&e); }
```

**Généralisation** aux entiers de plusieurs chiffres séparés par des espaces (`"+*5 10*12 3"` vaut 86) :

```c
static int eval_gen_rec(const char **s) {
  while (**s == ' ') (*s)++;                  /* on saute les espaces */
  char c = **s;
  if (c == '+' || c == '*') {
    (*s)++;
    int a = eval_gen_rec(s), b = eval_gen_rec(s);
    return c == '+' ? a + b : a * b;
  }
  int v = 0;
  while (**s >= '0' && **s <= '9') { v = 10 * v + (**s - '0'); (*s)++; }  /* lecture d'un nombre */
  return v;
}
```

---

## TD3 ex. 2 / TP3 : tri par tas d'un segment `t[l..r]`

Voir le cours, section 6.6 (code complet testé). À retenir pour la rédaction :

1. **Choix de la priorité** : pour un tri **croissant**, on veut un tas-**max**. À chaque étape, le max est envoyé à la fin de la zone non triée.
2. **Construction** : `fix_up` sur les positions 2 … n, soit n − 1 appels en O(log n) chacun : **O(n log n)**.
3. **Tri** : n − 1 fois (échange + `fix_down`) en O(log n) chacun : **O(n log n)**.
4. **Sans mémoire annexe** : tout se fait dans le segment, grâce à la macro `T(k) = t[l+k-1]`.

Test : `{9,9,5,3,8,1,7,2,6,4,9,9}` trié entre les indices 2 et 9 donne `{9,9,1,2,3,4,5,6,7,8,9,9}` ✓.

---

## TD4 : ABR (insertion à la racine itérative, partition, rééquilibrage, suppression)

Tout le code est dans le cours (sections 7.5 à 7.8). Voici les **justifications** demandées (« il faut montrer que l'arbre renvoyé est un ABR »).

### Ex. 1 : `insert_root_BST_it`

**Justification** : la fonction fait exactement les mêmes opérations que la version récursive (même suite de rotations, dans le même ordre). La pile mémorise les nœuds que la récursion aurait gardés dans sa pile d'appels. On l'a vérifié sur 300 arbres aléatoires : même ordre infixe et même forme.

### Ex. 2a : `partition_BST`

**Preuve que le résultat est un ABR, et que le sous-arbre gauche a k nœuds**, par récurrence sur la taille :
- Si t = k, on ne fait rien : la racine a bien k nœuds à gauche.
- Si t > k, par hypothèse de récurrence, `partition_BST(h->left, k)` est un ABR dont la racine x a k nœuds à gauche. La rotation droite fait de x la racine. Son sous-arbre gauche est inchangé (k nœuds), et une rotation préserve la propriété d'ABR.
- Si t < k : symétrique. Le nouveau sous-arbre gauche contient l'ancien sous-arbre gauche (t nœuds), l'ancienne racine (1) et les k − t − 1 nœuds de gauche de la sous-partition : t + 1 + (k − t − 1) = k ✓.

### Ex. 2b : `balance_BST`

On partitionne au rang n/2, ce qui donne ⌊n/2⌋ nœuds à gauche et n − 1 − ⌊n/2⌋ à droite (ces nombres diffèrent d'au plus 1). On recommence récursivement. On n'utilise que des rotations, donc le résultat est un ABR. Vérifié : la hauteur obtenue est toujours ⌊log₂ n⌋.

**Coût** : T(n) = 2T(n/2) + O(n²) dans le pire cas (la partition appelle `size` à chaque niveau). Ce n'est pas demandé, mais c'est bon à savoir.

### Ex. 3 : `delete_node_BST`

On remplace le nœud supprimé par `join_LR(gauche, droite)` : le minimum du sous-arbre droit remonte (`partition_BST(d, 0)`) et n'a donc **pas de fils gauche**, et on y accroche le sous-arbre gauche.
**Pourquoi c'est un ABR** : toutes les étiquettes de gauche sont ≤ v ≤ toutes celles de droite, donc ≤ le minimum de droite. Accrocher le sous-arbre gauche à gauche de ce minimum respecte la définition.

---

## TD5 ex. 1 : fusion de deux ABR

### a) Preuve que k″ est un ABR

Soit r la racine de h. Après insertion de r **à la racine** de k, on obtient k′ : r à la racine, à gauche les étiquettes de k qui sont ≤ r, à droite celles qui sont > r. C'est un ABR, car l'insertion à la racine n'utilise que des rotations et une insertion en feuille.
- Les étiquettes du sous-arbre gauche de h sont ≤ r. Insérer la racine de ce sous-arbre à la racine du sous-arbre gauche de k′ donne un ABR dont toutes les étiquettes restent ≤ r.
- De même à droite, avec des étiquettes ≥ r.
- Donc k″ vérifie la définition récursive d'un ABR.

### b) `join_BST`

```c
link join_BST(link a, link b) {
  if (b == NULL) return a;
  if (a == NULL) return b;
  b = insert_BST_root(b, a->label);      /* + 1 nœud alloué */
  b->left = join_BST(a->left, b->left);
  b->right = join_BST(a->right, b->right);
  free(a);                               /* − 1 nœud libéré : bilan nul */
  return b;
}
```

### c) Coût Θ(nm) dans le pire cas

- **Majoration** : chaque nœud de a est inséré à la racine d'un arbre formé de nœuds de b (au plus m). Cette insertion coûte au plus la hauteur, donc O(m). Avec n insertions, on obtient **O(nm)**.
- **Cas atteint** : b est filiforme (m nœuds, tous à droite), et a est filiforme vers la gauche avec des étiquettes décroissantes, toutes plus grandes que celles de b. Chaque insertion parcourt alors toute la branche de b (m comparaisons) et b reste filiforme. On obtient n × m, donc **Ω(nm)**.

---

## TD5 ex. 2 : insertions dans un LLRBT (vérifié par programme)

Arbre de départ (liens rouges : J→I, S→Q, W→U) :

```
                M
            /       \
           G         S
          / \       /  \
         D   J    Q*    W
            /    / \   /
           I*   O   R U*
```

### a) C'est un LLRBT
- C'est un ABR : l'ordre infixe est D G I J M O Q R S U W, qui est trié.
- Chaque branche a **2 liens noirs**. Exemple : M→G→D (2 noirs) ; M→S→Q→O (M-S noir, S-Q rouge, Q-O noir : 2 noirs).
- Aucun nœud n'a deux liens rouges, et les 3 liens rouges vont vers un fils **gauche**.

### b) L'arbre 2-3 correspondant (on écrase les liens rouges)

```
                 [M]
            /           \
         [G]            [Q S]
        /    \        /   |   \
     [D]   [I J]    [O]  [R]  [U W]
```

### c) Opérations pour chaque insertion (dans l'arbre **initial**)

| Clé | Dans l'arbre 2-3 | Opérations dans le LLRBT |
|---|---|---|
| A, B, C | [D] devient [A D] (ou B, C) | accrochage rouge à gauche de D, rien d'autre |
| E, F | [D] devient [D E] | accrochage rouge à **droite** de D, puis **rotation gauche de D** |
| H | [I J] devient [H I J], qui éclate : I monte → [G I] | accrochage de H à gauche de I ; **rot. droite de J** ; **flip I** ; **rot. gauche de G** |
| K, L | [I J] devient [I J K], qui éclate : J monte → [G J] | accrochage à droite de J ; **flip J** ; **rot. gauche de G** |
| N | [O] devient [N O] | accrochage rouge à gauche de O |
| P | [O] devient [O P] | accrochage à droite de O ; **rot. gauche de O** |
| T | [U W] → [T U W] éclate, U monte : [Q S U] éclate, S monte : [M S] | accrochage à gauche de U ; **rot. droite de W** ; **flip U** ; **flip S** ; **rot. gauche de M** |
| V | [U W] → [U V W] éclate, V monte, etc. | accrochage à droite de U ; **rot. gauche de U** ; **rot. droite de W** ; **flip V** ; **flip S** ; **rot. gauche de M** |
| X, Y, Z | [U W] → [U W X] éclate, W monte, etc. | accrochage à droite de W ; **flip W** ; **flip S** ; **rot. gauche de M** |

### d) LLRBT après insertion de Z

```
                  S
              /        \
            M*           W
          /    \        /  \
         G      Q      U    Z
        / \    / \
       D   J  O   R
          /
         I*
```

Liens rouges : S→M et J→I. Arbre 2-3 : racine [M S], et chaque branche a 2 liens noirs ✓.

---

## TD6 : tri par arbre rouge-noir

### a) `tri_RB`

```c
static void fill_inorder(link h, int *tab, int *i) {
  if (h == NULL) return;
  fill_inorder(h->left, tab, i);
  tab[(*i)++] = h->label;               /* parcours infixe = ordre croissant */
  fill_inorder(h->right, tab, i);
}

void tri_RB(int *tab, int n) {
  link root = NULL;
  for (int i = 0; i < n; i++) {
    root = insert_LLRB(root, tab[i]);
    root->red = 0;
  }
  int i = 0;
  fill_inorder(root, tab, &i);
  delete_tree(&root);                   /* libérer ! */
}
```

**Coût** : un LLRBT à k nœuds a une hauteur O(log k), donc chaque insertion est en O(log n). Les n insertions coûtent O(n log n), le parcours infixe O(n). **Total : O(n log n).**

### b) Avec un ABR standard

Si le tableau est déjà trié, chaque insertion descend toute la branche : 0 + 1 + … + (n − 1) = n(n − 1)/2 comparaisons. Le pire cas est en **Θ(n²)**.

---

## TP noté du 3 avril 2026 : les fonctions demandées

En plus de `insert_BST_it`, `insert_BST_root_it`, `delete_node_BST`, `balance_BST` et `join_BST` (voir plus haut), il fallait :

```c
/** Prédécesseur de la racine : le nœud de plus FAIBLE priorité du sous-arbre gauche,
    c'est-à-dire le plus à DROITE du sous-arbre gauche */
link predecessor_BST(link h) {
  if (h == NULL || h->left == NULL) return NULL;
  link x = h->left;
  while (x->right != NULL) x = x->right;
  return x;
}

/** Suppression sans partition, avec le prédécesseur */
link remove_node_BST(link h, item v) {
  if (h == NULL) return NULL;
  if (less(v, h->label)) { h->left = remove_node_BST(h->left, v);   return h; }
  if (less(h->label, v)) { h->right = remove_node_BST(h->right, v); return h; }
  /* ici h->label == v */
  if (h->left == NULL) { link d = h->right; free(h); return d; }   /* pas de fils gauche */
  link p = predecessor_BST(h);
  if (p == h->left) h->left = p->left;                 /* on détache p ... */
  else {
    link q = h->left;
    while (q->right != p) q = q->right;
    q->right = p->left;                                /* ... qui n'a pas de fils droit */
  }
  h->label = p->label;                                 /* p prend la place de v */
  free(p);
  return h;
}
```

**Analyse de complexité (pour `analyse.txt`)** : on descend une branche pour trouver v, puis on continue sur une branche du sous-arbre gauche pour trouver le prédécesseur. Le travail est constant à chaque nœud, donc **O(hauteur)**. C'est **O(n)** dans le pire cas (arbre filiforme) et **O(log n)** en moyenne.

---

## Partiel de mai 2026 : corrigé commenté

### Ex. 1A : nombre de nœuds d'étiquette v

```c
int nbre_etiquette_AB(link h, int v) {
  int res = 0;
  if (h) {
    if (h->label == v) ++res;
    res += nbre_etiquette_AB(h->left, v) + nbre_etiquette_AB(h->right, v);
  }
  return res;
}
```

### Ex. 1B : nombre de comparaisons

C(0) = 0 et C(n + 1) = 1 + C(m) + C(n − m) pour un certain m. Par récurrence forte, **C(n) = n**. Pour l'hérédité : 1 + m + (n − m) = n + 1.

### Ex. 2 : tas (priorité au plus GRAND)

- **2A** : complet et tassé à gauche, et chaque étiquette est ≥ celles de ses fils.
- **2B** : `t = 16 | 88 71 77 50 58 67 15 33 6 9 36 0 43 0 12 11` (vérifié par programme).
- **2C** : `test_tas`, voir le cours, section 6.7.

**Détail du début de 2B** (pour t'entraîner à la méthode) :
- 33 → [33]
- 77 → [33, 77] : 77 > 33, échange → [77, 33]
- 43 → [77, 33, 43] : 43 < 77, rien
- 71 → en position 4, père 33 : échange → position 2, père 77 : stop → [77, 71, 43, 33]
- 36 → en position 5, père 71 : stop
- 88 → en position 6, père 43 : échange → position 3, père 77 : échange → racine → [88, 71, 77, 33, 36, 43]
- … et ainsi de suite.

### Ex. 3 : ABR avec priorité au plus GRAND (les grands à **gauche**)

- **3A** : pour tout nœud, étiquette ≤ celles de **tout** son sous-arbre gauche et ≥ celles de **tout** son sous-arbre droit.
- **3B** `fusion_ABR(h, k)` (toute étiquette de h ≥ toute étiquette de k) : on accroche h à gauche du nœud **le plus à gauche** de k, ce qui coûte O(hauteur de k). Accrocher k à droite du plus à droite de h serait correct aussi, mais coûterait O(hauteur de h) : interdit par l'énoncé.
- **3C** `suppression_noeud_ABR` : descendre (v > label → gauche, puisque les grands sont à gauche), puis remplacer par `fusion_ABR(h->left, h->right)` et faire `free`. Coût O(hauteur).
- **3D/3E** `test_bornes_ABR` / `test_ABR` : voir le cours, section 7.10.

Toutes ces fonctions ont été testées sur 500 arbres aléatoires.

### Ex. 4 : LLRBT (priorité au plus PETIT)

Voir le cours, section 8.7 : les 6 opérations et l'arbre final, vérifiés par programme.
