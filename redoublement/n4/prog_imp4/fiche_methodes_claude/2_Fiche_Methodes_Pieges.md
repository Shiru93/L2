# Prog4 : fiche de révision (méthodes et pièges)

> La fiche à relire la veille et le matin du partiel.

---

## 🧠 1. Définitions à réciter mot pour mot

| Notion | Définition |
|---|---|
| Arbre binaire | vide, **ou** une racine + un couple **ordonné** (sous-arbre gauche, sous-arbre droit) d'arbres binaires |
| Taille | nombre de nœuds |
| Hauteur | longueur max (en **arêtes**) d'une branche ; **vide = −1**, un seul nœud = 0 |
| Feuille | nœud dont les deux sous-arbres sont vides |
| Équilibré | deux branches quelconques diffèrent en longueur d'au plus 1 |
| **Tas** (priorité au max) | ① complet et **tassé à gauche** ; ② chaque étiquette est **≥** celles de ses fils |
| **ABR** | pour tout nœud : étiquettes du sous-arbre gauche **≤** nœud **≤** étiquettes du sous-arbre droit |
| 2-3-4 équilibré | 2-, 3- et 4-nœuds, toutes les feuilles à la même profondeur |
| **LLRBT** | ABR + même nombre de liens **noirs** sur chaque branche + jamais 2 rouges consécutifs + liens rouges **toujours à gauche** |

## 🔢 2. Formules à connaître

- n nœuds internes → **n + 1** liens `NULL` (externes) ; **2n** liens au total.
- LCE = LCI + 2n.
- Hauteur ∈ [⌊log₂ n⌋ ; n − 1].
- Feuilles ∈ [1 ; ⌈n/2⌉].
- Catalan : C₀ = 1, $C_{n+1}=\sum_{k=0}^{n} C_k C_{n-k}$ ; 1, 1, 2, 5, 14, 42.
- Tas dans un tableau (indices à partir de 1) : fils = **2i** et **2i + 1**, père = **i/2**, nœuds internes = 1 … ⌊n/2⌋.

## ⏱️ 3. Complexités (à recopier dans les justifications)

| Opération | Coût |
|---|---|
| taille, hauteur, comptage, parcours | Θ(n) |
| tas : insertion, retrait du max | O(log n) |
| tri par tas | O(n log n) |
| ABR : recherche, insertion, sélection, pire cas | O(n) (arbre filiforme) |
| ABR : même chose, en moyenne | O(log n) |
| rotation | O(1) |
| ABR : opération qui suit **une seule branche** | O(hauteur) |
| fusion `join_BST` de tailles n et m, pire cas | Θ(nm) |
| rouge-noir / LLRBT : insertion et recherche, pire cas | **O(log n)** (≤ 2 log₂ n + 2 comparaisons) |
| tri par LLRBT | O(n log n) ; par ABR simple : **O(n²)** dans le pire cas |

---

## 🛠️ 4. Boîte à méthodes

### M1 : écrire une fonction récursive sur un arbre
1. **Cas vide** (`if (h == NULL) return …;`). Que vaut le résultat sur l'arbre vide ?
2. Appels sur `h->left` et `h->right`.
3. **Combiner** avec `h->label`.
4. Si la fonction **modifie** l'arbre : `h->left = f(h->left, …); return h;`

### M2 : compter les opérations (« exprimez le nombre de comparaisons en fonction de n »)
1. Poser C(n) = nombre d'opérations sur un arbre de taille n.
2. Écrire C(0) = … (cas vide), puis C(n + 1) = (coût local) + C(k) + C(n − k) pour un certain k.
3. Conjecturer (souvent C(n) = n ou cn) et le **prouver par récurrence forte**.

### M3 : dérécursifier avec une pile
1. **Descente** : `while (x != NULL) { push(x); x = bon_fils; }`
2. Faire le cas de base (créer la feuille, etc.).
3. **Remontée** : `while (!vide) { p = pop(); /* ce que la récursion faisait APRÈS l'appel */ }`
4. Penser à `delete_stack(&st);`

### M4 : simuler un tas à la main
- **Insertion** : écrire l'élément en fin de tableau, puis l'échanger avec son père (i/2) tant qu'il est plus grand.
- **Retrait du max** : `t[1] ↔ t[n]`, n−−, puis faire descendre `t[1]` en l'échangeant avec le **plus grand** de ses fils tant que ce fils est plus grand que lui.
- Dessiner l'arbre à côté du tableau aide énormément.

### M5 : ABR, les 6 fonctions qui tombent
| Fonction | Idée en une ligne |
|---|---|
| `search` | comparer, descendre à gauche ou à droite |
| `insert` (feuille) | descendre jusqu'à `NULL`, créer, `return h` |
| `select(k)` | t = taille gauche ; t > k → gauche ; t < k → droite avec k − t − 1 ; sinon racine |
| `insert_root` | insertion récursive **puis rotation** (droite si on est allé à gauche) |
| `partition(k)` | `select` **+ rotation** après chaque appel |
| `delete(v)` | trouver v, le remplacer par la **fusion** de ses deux sous-arbres, `free` |

### M6 : prouver qu'une fonction renvoie un ABR
- « Une rotation préserve l'ordre infixe, donc préserve la propriété d'ABR. »
- « On n'a modifié que des liens par des rotations / en accrochant un ABR dont toutes les étiquettes sont ≤ (ou ≥) … »
- Pour la fusion : « toutes les étiquettes de g sont ≤ celles de d, donc accrocher g à gauche du minimum de d respecte la définition ».

### M7 : vérifier qu'un arbre est un ABR
Passer des **bornes** (pointeurs, `NULL` = infini) qui se resserrent en descendant. **Jamais** une simple comparaison avec les fils directs.

### M8 : simuler une insertion dans un LLRBT
1. Dessiner l'arbre **2-3** correspondant (écraser les liens rouges).
2. Insérer dans le 2-3 : 2-nœud → 3-nœud (rien à éclater) ; 3-nœud → 4-nœud temporaire → **éclater** (clé du milieu vers le père), et ainsi de suite en remontant.
3. Côté LLRBT : accrocher le nœud **rouge**, puis **en remontant**, à chaque nœud, dans l'ordre :
   - **rot. gauche** si (droit rouge et gauche noir) ;
   - **rot. droite** si (gauche rouge et gauche-gauche rouge) ;
   - **flip** si (deux fils rouges).
4. Racine remise noire.
5. **Lister les opérations dans l'ordre** en nommant le nœud concerné : c'est ce que demande l'énoncé.

### M9 : pointeurs de fonctions
- Déclaration : `ret (*nom)(types);` avec des **parenthèses** autour de `*nom`.
- Type qui revient souvent : `typedef ret (*t_nom)(types);`
- Comparateur `qsort` : `int cmp(const void *a, const void *b)`, convertir **avant** de déréférencer.

---

## ⚠️ 5. Les pièges qui coûtent des points

1. **« Priorité au plus GRAND »** dans un ABR → les **grands à gauche**. Relire l'avertissement de **chaque** exercice : au partiel 2026, l'exercice 4 repassait au plus PETIT.
2. Oublier `return h;` à la fin d'une fonction qui modifie un ABR, ou oublier de **raccrocher** (`h->left = …`).
3. Oublier `free` lors d'une suppression, ou libérer **avant** d'avoir récupéré les fils.
4. Déréférencer `NULL` : tester `h != NULL` **avant** `h->left`. Avec `&&`, l'ordre compte : `h && h->label == v`.
5. Hauteur de l'arbre vide = **−1** (et non 0) dans la bibliothèque du cours.
6. Tas : prendre le **plus grand des deux fils** dans `fix_down`, et vérifier que `j < n` avant de lire `t[j+1]`.
7. Tas : indices à partir de **1**. Si l'énoncé met la taille dans `t[0]`, les données vont de `t[1]` à `t[n]`.
8. Tester un ABR en comparant seulement avec les fils directs : **faux**.
9. `malloc` sans `+1` pour le `'\0'` d'une chaîne.
10. Pour une rotation gauche, `h->right` doit être non `NULL`, et inversement.
11. Utiliser une fonction qui n'a pas été écrite dans une question antérieure : **interdit** au partiel.
12. LLRBT : un lien `NULL` est **noir**. Après un `flip`, le nœud devient rouge et peut déclencher une rotation **chez son père**.
13. Changer les **noms** imposés (fonctions, paramètres) : sanctionné.

---

## 📋 6. Code à savoir écrire sans réfléchir

```c
link rotate_right(link h) { link x = h->left;  h->left = x->right; x->right = h; return x; }
link rotate_left(link h)  { link x = h->right; h->right = x->left; x->left = h;  return x; }

int size(link h)   { return h == NULL ? 0 : 1 + size(h->left) + size(h->right); }
int height(link h) { if (h == NULL) return -1; int g = height(h->left), d = height(h->right); return 1 + (g > d ? g : d); }

link select_BST(link h, int k) {
  if (h == NULL) return NULL;
  int t = size(h->left);
  if (t > k) return select_BST(h->left, k);
  if (t < k) return select_BST(h->right, k - t - 1);
  return h;
}

link partition_BST(link h, int k) {
  if (h == NULL) return NULL;
  int t = size(h->left);
  if (t > k)      { h->left = partition_BST(h->left, k);           h = rotate_right(h); }
  else if (t < k) { h->right = partition_BST(h->right, k - t - 1); h = rotate_left(h); }
  return h;
}
```
