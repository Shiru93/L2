# PF2 : fiche de révision (méthodes et pièges)

> La fiche à relire la veille et le matin du partiel.

---

## 🧠 1. La table de Curry-Howard (à savoir par cœur)

| Je veux… | But / hypothèse | Tactique | Terme de preuve | Règle DN |
|---|---|---|---|---|
| prouver A → B | but `A -> B` | `intros hA` | `fun hA => …` | →I |
| utiliser h : A → B | but `B` | `apply h` (le but devient A) | `h hA` | →E |
| prouver A ∧ B | but `A /\ B` | `split` | `conj hA hB` | ∧I |
| utiliser h : A ∧ B | | `destruct h as [hA hB]` | `match h with conj hA hB => … end` | ∧E-g, ∧E-d |
| prouver A ∨ B | but `A \/ B` | `left` ou `right` | `or_introl hA` / `or_intror hB` | ∨I-g, ∨I-d |
| utiliser h : A ∨ B | | `destruct h as [hA \| hB]` | `match h with or_introl hA => … \| or_intror hB => … end` | ∨E |
| prouver ¬A | but `~ A` | `intros hA` (but : False) | `fun hA => …` | →I |
| utiliser hna : ¬A | but `False` | `apply hna` (but : A) | `hna hA` | →E |
| prouver n'importe quoi depuis False | | `exfalso` puis …, ou `destruct hF` | `False_ind P hF` | |
| prouver ∀x, P x | | `intros x` | `fun x => …` | ∀I |
| utiliser h : ∀x, P x | | `specialize (h t)` / `apply h` | `h t` | ∀E |
| prouver ∃x, P x | | `exists t` | `ex_intro _ t hP` | |
| utiliser h : ∃x, P x | | `destruct h as [x hP]` | `match h with ex_intro _ x hP => … end` | |
| conclure avec une hypothèse | | `exact h` / `assumption` | `h` | Ax |

## 🛠️ 2. Méthodes

### M1 : les 3 preuves d'un lemme de logique (12 pts à chaque partiel !)
1. **D'abord les tactiques** : `intros` tout ce qui est possible ; `destruct` les ∧ et ∨ des hypothèses ; ensuite `split`, `left`, `right` ou `apply` selon la forme du but.
2. **Traduire en terme** : chaque `intros x` devient `fun x =>` ; chaque `destruct` devient `match … with … end` ; chaque `split` devient `conj _ _` ; `left`/`right` deviennent `or_introl`/`or_intror` ; `apply h` puis `exact a` devient `h a`.
3. **Arbre** : on le construit **de bas en haut**, en partant de `⊢ conclusion`. Chaque `intros` ajoute une hypothèse à Γ (→I). Les feuilles sont des **Ax**. Un `destruct` sur un ∨ donne une règle ∨E à **trois** prémisses.
4. Vérifier que chaque `fun`, `match` et parenthèse est bien fermé (`end` !).

### M2 : trouver le type d'une fonction OCaml
1. Un type inconnu par paramètre.
2. Lire le corps : chaque application `f a b` impose `τf = τa -> τb -> τres`.
3. Unifier, puis renommer en `'a`, `'b`, … dans l'ordre d'apparition.
4. Ne pas oublier : la **flèche est associative à droite**, l'**application associative à gauche**.

### M3 : évaluer pas à pas
Une seule réduction par ligne, en indiquant laquelle (définition de f, β-réduction, règle `xxx_cons`…).

### M4 : une preuve par induction en Rocq
```coq
Proof.
  induction l as [| h t IH].     (* nat : [| p IH] ; arbre : [| l IHl k r IHr] *)
  - (* cas de base *) reflexivity.
  - (* hérédité *) simpl. rewrite IH. reflexivity.
Qed.
```
- Si l'hérédité bloque sur un `n + S m` ou un `l ++ []`, il manque un **lemme auxiliaire** (`add_succ_r`, `app_nil_r`…).
- Si l'IH est « trop faible » (elle parle d'un l2 fixé alors qu'il faut h :: l2), il faut **généraliser** : ne pas faire `intros l2` avant l'induction, ou écrire `induction l1 as [...] in l2 |- *`.

### M5 : la « preuve papier très détaillée »
```
On raisonne par induction sur X.
Cas X = [constructeur de base] : d'un côté … (règle) = … ; de l'autre … (règle) = … .
Cas X = [constructeur récursif], où [sous-terme] vérifie (IH) : …
  d'un côté : … = … (règle1) = … (règle2) = … (IH)
  de l'autre : … = … (règle3)
Les deux côtés sont égaux. ∎
```
- **Chaque `=` a sa justification** entre parenthèses : app_cons_l, length_cons, add_succ_l, IH, IH avec l2 ← h :: l2…
- Travailler **par les deux bouts**.

### M6 : `injection` et `discriminate`
- Même constructeur des deux côtés → `injection H as H1 H2`.
- Constructeurs différents (**après calcul**) → `discriminate H`, qui prouve **n'importe quel** but.
- Réflexe : pour un but `x <> y`, faire `intros H`, et le but devient `False`.

### M7 : prédicat inductif
1. Écrire chaque constructeur comme une **règle d'inférence**.
2. Prouver une instance : `apply` des constructeurs **vers l'arrière**, en partant de la conclusion.
3. Prouver une propriété de **tous** les éléments : `intros H. induction H as [...]`, avec un cas par constructeur et une IH par prémisse récursive.
4. Prouver qu'une instance est **fausse** : passer par une fonction booléenne (réflexion), ou faire une induction sur la preuve avec un énoncé renforcé.

### M8 : `if p h` dans une fonction
`destruct (p h)` (ou `destruct (p h) eqn:E` si on a besoin de garder l'information).

---

## ⚠️ 3. Les pièges

1. **`true` (bool) ≠ `True` (Prop)**, et **`false` ≠ `False`**.
2. `n + 0 = n` et `n + S m = S (n + m)` **ne se calculent pas** : induction obligatoire. Mais `0 + n` et `S n + m` se calculent.
3. `discriminate` échoue sur `n + 2 = 1` : il faut d'abord **faire calculer** (par exemple `rewrite add_comm in H`).
4. `intros` avant `induction` : l'IH devient **trop spécifique**.
5. Oublier le `end` d'un `match` en Rocq, ou mettre `->` au lieu de `=>`.
6. Dans un terme, `match h with conj hA hB => … end` : le constructeur s'appelle `conj`, pas `and`.
7. `~ A` est **`A -> False`** : pour prouver `~ A`, on fait `intros hA`.
8. `apply h in H` **détruit** l'ancienne H. Utiliser `as H'` pour la garder.
9. L'ordre des noms dans `induction t as [| l IHl k r IHr]` suit **l'ordre des arguments du constructeur**.
10. `exists` (tactique, pour prouver) n'est pas `ex` (le type).
11. Au partiel, **`lia` est interdit** sauf mention contraire.
12. `fold_left` / `fold_right` : vérifier l'**ordre des arguments** (`fold_right f l acc` mais `fold_left f acc l` en OCaml).
13. Ne pas confondre `'a * 'b -> 'c` (non curryfiée) et `'a -> 'b -> 'c` (curryfiée).

---

## 📋 4. Règles de réécriture de base (à recopier si besoin)

```
add_0_l     : 0 + n = n                  add_succ_l  : S n + m = S (n + m)
add_0_r     : n + 0 = n         (ind.)   add_succ_r  : n + S m = S (n + m)   (ind.)
add_comm    : n + m = m + n     (ind.)   add_assoc   : n + (m + p) = n + m + p (ind.)
app_nil_l   : [] ++ l = l                app_cons_l  : (h :: t) ++ l = h :: (t ++ l)
app_nil_r   : l ++ [] = l       (ind.)   app_assoc   : (l1 ++ l2) ++ l3 = l1 ++ (l2 ++ l3) (ind.)
length_nil  : length [] = 0              length_cons : length (h :: t) = S (length t)
map_nil     : map f [] = []              map_cons    : map f (h :: t) = f h :: map f t
mul : 0 * m = 0 ;  S n * m = m + n * m   (donc 2 * n se réduit en n + (n + 0))
```
