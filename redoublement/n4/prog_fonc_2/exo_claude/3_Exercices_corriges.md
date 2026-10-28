# PF2 : exercices corrigés et expliqués (TD 1 à 11)

> Toutes les preuves Rocq ci-dessous ont été **compilées** (Coq 8.16 + `From Coq Require Import ssreflect.`).
> Toutes les réponses OCaml ont été **vérifiées** dans l'interpréteur.
> Les deux partiels 2026 ont déjà un corrigé dans `n4/prog_fonc_2/partiels/` : refais-les **en temps limité** après ce fichier.

---

## Partie A : logique (TD2, TD3, ex. 1 des partiels)

### A1. `(A -> B) -> (B -> C) -> A -> C`

**Terme** : `exact (fun hab hbc ha => hbc (hab ha)).`

**Tactiques** :
```coq
intros hab hbc ha. apply hbc. apply hab. exact ha.
```

**Arbre** (Γ = A→B, B→C, A) :
```
 ────────── Ax   ───── Ax
  Γ ⊢ A→B        Γ ⊢ A
 ──────────────────────── →E    ────────── Ax
          Γ ⊢ B                  Γ ⊢ B→C
 ──────────────────────────────────────── →E
                 Γ ⊢ C
 ──────────────────────────────────────── →I (×3)
        ⊢ (A→B) → (B→C) → A → C
```

### A2. `(A \/ B) /\ C -> (A /\ C) \/ (B /\ C)` (distributivité)

**Terme** :
```coq
exact (fun h => match h with conj hab hC =>
         match hab with
         | or_introl hA => or_introl (conj hA hC)
         | or_intror hB => or_intror (conj hB hC)
         end end).
```

**Tactiques** :
```coq
intros h. destruct h as [hab hC]. destruct hab as [hA | hB].
- left. split. + exact hA. + exact hC.
- right. split. + exact hB. + exact hC.
```
Version courte : `intros [[hA | hB] hC]; [left | right]; split; assumption.`

**Arbre** (Γ = (A∨B)∧C) :
```
                    ────── Ax  ───── ∧E-d        ────── Ax  ───── ∧E-d
                   Γ,A ⊢ A    Γ,A ⊢ C           Γ,B ⊢ B    Γ,B ⊢ C
                   ───────────────── ∧I         ───────────────── ∧I
 ───── ∧E-g          Γ,A ⊢ A∧C                    Γ,B ⊢ B∧C
 Γ ⊢ A∨B           ──────────────────── ∨I-g    ──────────────────── ∨I-d
                   Γ,A ⊢ (A∧C)∨(B∧C)            Γ,B ⊢ (A∧C)∨(B∧C)
 ───────────────────────────────────────────────────────────────────── ∨E
                         Γ ⊢ (A∧C)∨(B∧C)
                  ──────────────────────────── →I
                  ⊢ (A∨B)∧C → (A∧C)∨(B∧C)
```
(Pour obtenir C à partir de Γ, on utilise Ax sur (A∨B)∧C puis ∧E-d. On l'abrège ici.)

### A3. `~ (A \/ B) -> ~ A /\ ~ B` (De Morgan)

**Terme** : `exact (fun h => conj (fun hA => h (or_introl hA)) (fun hB => h (or_intror hB))).`

**Tactiques** :
```coq
intros h. split.
- intros hA. apply h. left. exact hA.
- intros hB. apply h. right. exact hB.
```

**Arbre** (Γ = ¬(A∨B)) : la branche gauche est
```
               ─────── Ax
               Γ,A ⊢ A
 ─────────── Ax ────────── ∨I-g
 Γ,A ⊢ ¬(A∨B)   Γ,A ⊢ A∨B
 ───────────────────────── →E
        Γ,A ⊢ False
       ───────────── →I
         Γ ⊢ ¬A
```
La branche droite est symétrique (avec ∨I-d). On combine les deux par ∧I, puis →I.

> 💡 ¬A est **A → False**, donc prouver ¬A, c'est faire →I, et utiliser ¬(A∨B), c'est faire →E.

### A4. `(A -> B) -> ~ B -> ~ A` (contraposée)

**Terme** : `exact (fun hab hnb ha => hnb (hab ha)).`
**Tactiques** : `intros hab hnb ha. apply hnb. apply hab. exact ha.`

### A5. Curryfication (TD3 ex. 3)

- `(A -> B -> C) -> (A /\ B -> C)` : `exact (fun h '(conj hA hB) => h hA hB).`
- `(A /\ B -> C) -> (A -> B -> C)` : `exact (fun h hA hB => h (conj hA hB)).`

**Que dire de ces deux preuves ?** Ce sont exactement les fonctions `uncurry` et `curry` d'OCaml. **Prouver, c'est programmer.**

---

## Partie B : OCaml, typage et ordre supérieur (TD3, TD4, TD11)

### B1. TD3 ex. 1 : `let foo = fun x -> fun y -> if x then y + 1 else y - 1`
- `x` est utilisé comme condition, donc `bool`. `y + 1` force `y : int`, et le résultat est `int`.
- **Type : `bool -> int -> int`**.
- `foo true` est la fonction successeur, `foo false` la fonction prédécesseur (application partielle).

### B2. Types à connaître (vérifiés avec `ocaml`)

| | Type |
|---|---|
| `curry` | `('a * 'b -> 'c) -> 'a -> 'b -> 'c` |
| `uncurry` | `('a -> 'b -> 'c) -> 'a * 'b -> 'c` |
| `const` | `'a -> 'b -> 'a` |
| `flip` | `('a -> 'b -> 'c) -> 'b -> 'a -> 'c` |
| `compose` | `('a -> 'b) -> ('c -> 'a) -> 'c -> 'b` |
| `twice` | `('a -> 'a) -> 'a -> 'a` |
| `List.fold_left` | `('a -> 'b -> 'a) -> 'a -> 'b list -> 'a` |
| `List.fold_right` | `('a -> 'b -> 'b) -> 'a list -> 'b -> 'b` |

### B3. Évaluations (vérifiées)

- `twice (fun x -> x * 3) 2` = (2 × 3) × 3 = **18**
- `compose (fun x -> x + 1) (fun x -> x * 10) 4` = 40 + 1 = **41**
- `flip (-) 1 10` = 10 − 1 = **9**
- `twice twice (fun x -> x + 1) 0` = **4**. En effet, `twice twice f = twice (twice f)` applique f quatre fois.

### B4. TD11 ex. 1

1. Types : voir le tableau B2.
2. a) `fold_right (+) [10; 42; 3] 0` = 10 + (42 + (3 + 0)) = **55**
   b) `fold_left (+) 0 [10; 42; 3]` = ((0 + 10) + 42) + 3 = **55**
3. `let repeat s n = String.concat "" (List.init n (fun _ -> s))`, de type `string -> int -> string`.
4. a) `fold_right repeat [2; 3; 4] "foo"` est **mal typé**. fold_right attend `f : 'a -> 'b -> 'b`, où `'a` est le type des éléments (int). Or repeat prend d'abord une string.
   b) `fold_left repeat "foo" [2; 3; 4]` est **bien typé** (`'a = string`, `'b = int`). Il vaut "foo" répété 2 × 3 × 4 = **24 fois**.
5. Avec `count_letter : string -> int -> int` :
   a) `fold_right count_letter [...] 25` est **bien typé**. Il vaut `count_letter "barbazbar" (count_letter "bouh" (count_letter "pacha" (count_letter "zazie" 25)))`. Les étapes : z apparaît 2 fois dans "zazie", puis la lettre 2 (c) apparaît 1 fois dans "pacha", puis la lettre 1 (b) apparaît 1 fois dans "bouh", puis b apparaît **3** fois dans "barbazbar". Résultat : **3**.
   b) `fold_left count_letter 25 [...]` est **mal typé** : l'accumulateur doit être une string.

### B5. TD11 ex. 2 : tout avec `fold` (vérifié)

```ocaml
let maximum l   = List.fold_left max min_int l
let length l    = List.fold_left (fun acc _ -> acc + 1) 0 l
let occ x l     = List.fold_left (fun acc y -> if y = x then acc + 1 else acc) 0 l
let flatten ll  = List.fold_right (@) ll []                 (* [[1;2];[3];[4;5]] -> [1;2;3;4;5] *)
let all p l     = List.fold_left (fun acc x -> acc && p x) true l
let any p l     = List.fold_left (fun acc x -> acc || p x) false l
let max_opt l   = List.fold_left
                    (fun acc x -> match acc with None -> Some x | Some m -> Some (max m x))
                    None l
let rev l       = List.fold_left (fun acc x -> x :: acc) [] l
let map f l     = List.fold_right (fun x acc -> f x :: acc) l []
```

> 💡 **Méthode** : choisir la **valeur pour la liste vide** (l'accumulateur initial), puis « comment je mets à jour l'accumulateur avec un élément ».

---

## Partie C : induction sur nat et list (TD5, partiel 1)

### C1. `add_succ_r : n + S m = S (n + m)`

**Rocq** :
```coq
induction n as [| p IH].
- rewrite 2!add_0_l. reflexivity.
- rewrite 2!add_succ_l IH. reflexivity.
```

**Papier** : induction sur n.
- **n = 0** : 0 + S m = S m (add_0_l), et S(0 + m) = S m (add_0_l) ✓.
- **n = S p**, avec (IH) p + S m = S(p + m) : S p + S m = S(p + S m) (add_succ_l) = S(S(p + m)) (IH). De l'autre côté, S(S p + m) = S(S(p + m)) (add_succ_l) ✓.

### C2. `add_comm : n + m = m + n`

```coq
induction n as [| p IH].
- rewrite add_0_l add_0_r. reflexivity.
- rewrite add_succ_l add_succ_r IH. reflexivity.
```

**Papier** :
- **n = 0** : 0 + m = m (add_0_l) et m + 0 = m (add_0_r) ✓.
- **n = S p** : S p + m = S(p + m) (add_succ_l) = S(m + p) (IH), et m + S p = S(m + p) (add_succ_r) ✓.

### C3. `half (double n) = n` (partiel 1)

```coq
Fixpoint double n := match n with 0 => 0 | S p => S (S (double p)) end.
Fixpoint half n := match n with 0 | 1 => 0 | S (S p) => S (half p) end.
```

Papier, cas n = S p : half(double(S p)) = half(S(S(double p))) (double_succ) = S(half(double p)) (half_succ_succ) = S p (IH) ✓.

### C4. `length (map f l) = length l`

```coq
induction l as [| h t IH].
- reflexivity.
- rewrite map_cons 2!length_cons IH. reflexivity.
```

Papier, cas h :: t : length(map f (h :: t)) = length(f h :: map f t) (map_cons) = S(length(map f t)) (length_cons) = S(length t) (IH) = length(h :: t) (length_cons, de droite à gauche) ✓.

### C5. `map f (l1 ++ l2) = map f l1 ++ map f l2`

```coq
induction l1 as [| h t IH].
- reflexivity.
- rewrite app_cons_l 2!map_cons app_cons_l IH. reflexivity.
```

Papier, cas h :: t :
- d'un côté, map f ((h :: t) ++ l₂) = map f (h :: (t ++ l₂)) (app_cons_l) = f h :: map f (t ++ l₂) (map_cons) = f h :: (map f t ++ map f l₂) (IH) ;
- de l'autre, map f (h :: t) ++ map f l₂ = (f h :: map f t) ++ map f l₂ (map_cons) = f h :: (map f t ++ map f l₂) (app_cons_l) ✓.

### C6. `rev_append` et l'IH généralisée (partiel 1, ex. 4)

**À retenir** : comme `rev_append (h :: t) l2 = rev_append t (h :: l2)`, l'IH doit valoir **pour tout l2**. Dans la preuve papier, on écrit « (IH avec l2 ← h :: l2) ». Le corrigé officiel du partiel 1 le fait très bien : relis-le.

---

## Partie D : injection et discriminate (TD6)

### D1. Ex. 1 : état après `injection`
1. `S (S (S n)) = S (S m)` → **`S n = m`**, puis `exact H`.
2. `2 + S n = S (S m)` se calcule en `S (S (S n)) = S (S m)` → **`S n = m`**.
3. `injection H as Hn Hl` donne **`Hn : 2 = n`** et **`Hl : l1 = l2`**, puis `split; assumption`.
4. `[1;2;3] ++ l1` se calcule en `1 :: 2 :: 3 :: l1`, d'où **`3 :: l1 = l2`**.

### D2. Ex. 2 : `discriminate` réussit-il ?

| Lemme | Égalité après calcul | Résultat |
|---|---|---|
| `4 <> 2` | `S S S S 0 = S S 0`, donc `S S 0 = 0` | ✅ réussit |
| `2 + n <> 1` | `S (S n) = S 0`, donc `S n = 0` | ✅ réussit |
| `S (S n) <> 2` | `S S n = S S 0`, donc `n = 0` | ❌ **échoue** (le lemme est d'ailleurs faux pour n = 0 !) |
| `n + 2 <> 1` | `n + 2` ne se calcule pas | ❌ **échoue** (il faut d'abord `rewrite add_comm in H`) |
| `42 :: l <> []` | `cons = nil` | ✅ réussit |
| `negb (negb true) <> false` | `true = false` | ✅ réussit |

### D3. Ex. 3 : éliminer les cas impossibles

```coq
Lemma negb_eq_true (b : bool) : negb b = true -> b = false.
Proof. destruct b. - intros H. discriminate H. - intros _. reflexivity. Qed.

Lemma app_eq_nil {A} (l1 l2 : list A) : l1 ++ l2 = [] -> l1 = [] /\ l2 = [].
Proof. destruct l1 as [| h t]. - intros H. split. + reflexivity. + exact H.
                               - intros H. discriminate H. Qed.
```

### D4. Ex. 4 : `all_filter` et `any_filter`

```coq
Lemma all_filter {A} (p : A -> bool) (l : list A) : all p l = true -> filter p l = l.
Proof.
  induction l as [| h t IH].
  - intros _. reflexivity.
  - simpl. destruct (p h).
    + intros H. rewrite (IH H). reflexivity.
    + intros H. discriminate H.          (* all p (h::t) = false, impossible *)
Qed.

Lemma any_filter {A} (p : A -> bool) (l : list A) : any p l = true -> filter p l <> [].
Proof.
  induction l as [| h t IH].
  - intros H. discriminate H.
  - simpl. destruct (p h).
    + intros _ H. discriminate H.        (* h :: ... <> [] *)
    + exact IH.
Qed.
```

---

## Partie E : arbres (TD7, partiel 2)

```coq
Fixpoint numNodes {A} (t : btree A) :=
  match t with emptyTree => 0 | node l _ r => S (numNodes l + numNodes r) end.
Fixpoint mirror {A} (t : btree A) :=
  match t with emptyTree => emptyTree | node l k r => node (mirror r) k (mirror l) end.
Fixpoint prefixDFS {A} (t : btree A) : list A :=
  match t with emptyTree => [] | node l k r => k :: (prefixDFS l ++ prefixDFS r) end.
Fixpoint perfect {A} (n : nat) (a : A) : btree A :=
  match n with 0 => emptyTree | S p => node (perfect p a) a (perfect p a) end.
```

### E1. `numNodes (mirror t) = numNodes t`

```coq
induction t as [| l IHl k r IHr].
- reflexivity.
- simpl. rewrite IHl IHr. rewrite (Nat.add_comm (numNodes r)). reflexivity.
```

**Résultat supplémentaire nécessaire : `add_comm`.**

Papier, cas `node l k r` : numNodes(mirror(node l k r)) = numNodes(node (mirror r) k (mirror l)) = S(numNodes(mirror r) + numNodes(mirror l)) = S(numNodes r + numNodes l) (IHr, IHl) = S(numNodes l + numNodes r) (add_comm) = numNodes(node l k r) ✓.

### E2. `length (prefixDFS t) = numNodes t`
Il faut `length_app` (prouvé en partie C) : `simpl. rewrite length_app IHl IHr. reflexivity.`

### E3. `S (numNodes (perfect n a)) = 2 ^ n`
Cas S p : S(numNodes(perfect (S p) a)) = S(S(N + N)), où N = numNodes(perfect p a). Par IH, S N = 2^p. Donc S(S(N + N)) = S N + S N (add_succ_l, add_succ_r) = 2^p + 2^p = 2 × 2^p = 2^(S p) ✓.

### E4. Arbres stricts : `numLeaves t = S (numInner t)`
```coq
induction t as [k | l IHl k r IHr].
- reflexivity.
- simpl. rewrite IHl IHr add_succ_l add_succ_r. reflexivity.
  (* S a + S b  ->  S (a + S b)  ->  S (S (a + b)) *)
```
Ce n'est **pas** valable pour les arbres non stricts : un nœud avec un seul fils ne crée pas de feuille supplémentaire.

---

## Partie F : prédicats inductifs et réflexion (TD9, TD10, partiel 2)

### F1. `eqb` sur nat (TD9) : voir le cours, section 8 (preuve compilée)

`eqb_refl` (induction simple), puis `eq_eqb` (`intros H. rewrite H. apply eqb_refl.`), puis `eqb_eq` (induction **généralisée** sur m, `discriminate` pour les cas croisés).

### F2. `Permutation [1;2;3] [2;1;3]`
`apply perm_swap.` Attention : perm_swap donne `Permutation (y :: x :: l) (x :: y :: l)`, et l'unification trouve x = 2, y = 1, l = [3].

### F3. `sorted [1; 3; 7]`
```coq
apply cons_sorted.
- apply cons_sorted.
  + exact (one_sorted 7).
  + apply le_S, le_S, le_S, le_S, le_n.     (* 3 <= 7 : 4 fois le_S, puis le_n *)
- apply le_S, le_S, le_n.                   (* 1 <= 3 *)
```

### F4. `even` et sa réflexion
```coq
Lemma even_evenb (n : nat) : even n -> evenb n = true.
Proof. intros H. induction H as [| k Hk IH]. - reflexivity. - simpl. exact IH. Qed.

Lemma not_even_1 : ~ even 1.
Proof. intros H. apply even_evenb in H. simpl in H. discriminate H. Qed.
```

> 💡 Pour prouver qu'une instance d'un prédicat inductif est **fausse**, passer par une **fonction booléenne** et `discriminate` est la méthode la plus simple.

### F5. Partiel 2 : le prédicat `mystere`
Relis la correction de l'exercice 3 dans `n4/prog_fonc_2/partiels/p2/` : `mystere 5 3` se prouve par `apply msymm. apply mSS. apply mn.` (vérifié).
