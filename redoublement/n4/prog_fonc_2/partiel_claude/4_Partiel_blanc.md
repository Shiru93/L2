# PF2 : partiel blanc (3 h, sur papier)

> Même structure que les partiels 2026. Barème sur 50 (comme les vrais).
> `lia` est interdit. Les définitions et règles de déduction naturelle sont rappelées en fin de sujet (comme au vrai partiel).

---

## Exercice 1 : Logique (12 pts)

A, B et C sont des propositions quelconques. Pour chaque lemme, donner :
**(a)** une preuve avec un seul terme dans `exact` ;
**(b)** une preuve avec des tactiques (`exact` seulement à la fin, sur une hypothèse) ;
**(c)** un arbre de déduction naturelle.

1. (4 pts) `Lemma l1 : (A /\ B) \/ C -> (A \/ C) /\ (B \/ C).`
2. (4 pts) `Lemma l2 : (A -> B /\ C) -> (A -> B) /\ (A -> C).`
3. (4 pts) `Lemma l3 : ~ A \/ ~ B -> ~ (A /\ B).`

## Exercice 2 : Typage OCaml (10 pts)

```ocaml
let twice f x = f (f x)
let compose f g x = f (g x)
let flip f x y = f y x
```

1. (1 pt) Écrire `twice` sans sucre syntaxique (avec `fun`).
2. (2 pts) Donner les types de `twice`, `compose` et `flip`.
3. (1 pt) Valeur de `twice (fun x -> x * 3) 2` ?
4. (1 pt) Valeur de `compose (fun x -> x + 1) (fun x -> x * 10) 4` ?
5. (1 pt) Valeur de `flip (-) 1 10` ?
6. (2 pts) Valeur de `twice twice (fun x -> x + 1) 0` ? Justifier.
7. (2 pts) Évaluer `List.fold_right (-) [10; 20] 100` et `List.fold_left (-) 100 [10; 20]`. Pourquoi les résultats diffèrent-ils ?

## Exercice 3 : Listes (14 pts)

On dispose de `app` (notation `++`), `length` et des règles app_nil_l, app_cons_l, length_nil, length_cons, add_0_l, add_succ_l. On définit :

```coq
Fixpoint map {A B : Type} (f : A -> B) (l : list A) :=
  match l with [] => [] | h :: t => f h :: map f t end.

Fixpoint count {A : Type} (p : A -> bool) (l : list A) :=
  match l with
  | [] => 0
  | h :: t => if p h then S (count p t) else count p t
  end.
```

1. (1 pt) Énoncer les règles de réécriture map_nil et map_cons. Comment les prouver ?
2. (1 pt) Évaluer pas à pas, en justifiant chaque étape : `map S [1; 2]`.
3. (3 pts) Preuve en Rocq **et** preuve papier très détaillée de `length (map f l) = length l`.
4. (4 pts) Preuve papier très détaillée de `map f (l1 ++ l2) = map f l1 ++ map f l2`.
5. (5 pts) Preuve en Rocq de `count p (l1 ++ l2) = count p l1 + count p l2`. Quelle tactique permet de traiter le `if` ?

## Exercice 4 : Arbres (6 pts)

```coq
Inductive btree (A : Type) := emptyTree | node (l : btree A) (k : A) (r : btree A).
Fixpoint mirror {A} (t : btree A) :=
  match t with emptyTree => emptyTree | node l k r => node (mirror r) k (mirror l) end.
Fixpoint sum (t : btree nat) :=
  match t with emptyTree => 0 | node l k r => sum l + k + sum r end.
```

1. (3 pts) Preuve papier très détaillée de `mirror (mirror t) = t`.
2. (3 pts) Preuve en Rocq de `sum (mirror t) = sum t`, sans `lia`. On peut utiliser `add_comm` et `add_assoc : n + (m + p) = n + m + p`.

## Exercice 5 : Prédicat inductif (8 pts)

```coq
Inductive even : nat -> Prop :=
| even0 : even 0
| evenSS (n : nat) : even n -> even (S (S n)).

Fixpoint evenb (n : nat) : bool :=
  match n with 0 => true | 1 => false | S (S p) => evenb p end.
```

1. (1 pt) Écrire les règles d'inférence correspondant à `even`.
2. (2 pts) Prouver `even 4` : avec un terme, avec des tactiques et avec un arbre de dérivation.
3. (2 pts) Prouver `forall n, even (double n)`, où `double` est celle du partiel 1.
4. (2 pts) Prouver `forall n m, even n -> even m -> even (n + m)`. Sur quoi fait-on l'induction ?
5. (1 pt) Prouver `even n -> evenb n = true`, puis en déduire `~ even 1`.

---
---

# CORRIGÉ (toutes les preuves Rocq ont été compilées)

## Ex. 1

### 1. `(A /\ B) \/ C -> (A \/ C) /\ (B \/ C)`

(a)
```coq
exact (fun h => match h with
  | or_introl (conj hA hB) => conj (or_introl hA) (or_introl hB)
  | or_intror hC => conj (or_intror hC) (or_intror hC)
  end).
```

(b)
```coq
intros h. destruct h as [hAB | hC].
- destruct hAB as [hA hB]. split.
  + left. exact hA.
  + left. exact hB.
- split.
  + right. exact hC.
  + right. exact hC.
```

(c) Γ = (A∧B)∨C. On applique ∨E sur Γ ⊢ (A∧B)∨C (obtenu par Ax), avec deux branches :
```
Branche A∧B :                                 Branche C :
 Γ,A∧B ⊢ A∧B (Ax)    Γ,A∧B ⊢ A∧B (Ax)          Γ,C ⊢ C (Ax)     Γ,C ⊢ C (Ax)
 ──────────── ∧E-g   ──────────── ∧E-d         ────────── ∨I-d  ────────── ∨I-d
 Γ,A∧B ⊢ A           Γ,A∧B ⊢ B                 Γ,C ⊢ A∨C        Γ,C ⊢ B∨C
 ──────────── ∨I-g   ──────────── ∨I-g         ─────────────────────────── ∧I
 Γ,A∧B ⊢ A∨C         Γ,A∧B ⊢ B∨C                  Γ,C ⊢ (A∨C)∧(B∨C)
 ──────────────────────────────── ∧I
     Γ,A∧B ⊢ (A∨C)∧(B∨C)

 Γ ⊢ (A∧B)∨C    Γ,A∧B ⊢ (A∨C)∧(B∨C)    Γ,C ⊢ (A∨C)∧(B∨C)
 ─────────────────────────────────────────────────────── ∨E
                 Γ ⊢ (A∨C)∧(B∨C)
           ───────────────────────────── →I
           ⊢ (A∧B)∨C → (A∨C)∧(B∨C)
```

### 2. `(A -> B /\ C) -> (A -> B) /\ (A -> C)`

(a)
```coq
exact (fun h => conj (fun hA => match h hA with conj hB _ => hB end)
                     (fun hA => match h hA with conj _ hC => hC end)).
```

(b)
```coq
intros h. split.
- intros hA. destruct (h hA) as [hB hC]. exact hB.
- intros hA. destruct (h hA) as [hB hC]. exact hC.
```

(c) Γ = A→(B∧C). Branche gauche : Γ,A ⊢ A→(B∧C) (Ax) et Γ,A ⊢ A (Ax) donnent Γ,A ⊢ B∧C (→E), puis Γ,A ⊢ B (∧E-g), puis Γ ⊢ A→B (→I). La branche droite est la même, avec ∧E-d. On termine par ∧I, puis →I.

### 3. `~ A \/ ~ B -> ~ (A /\ B)`

(a)
```coq
exact (fun h hAB => match hAB with conj hA hB =>
         match h with or_introl hnA => hnA hA | or_intror hnB => hnB hB end end).
```

(b)
```coq
intros h hAB. destruct hAB as [hA hB]. destruct h as [hnA | hnB].
- apply hnA. exact hA.
- apply hnB. exact hB.
```

(c) Γ = ¬A∨¬B, A∧B. Le but est False (car ¬(A∧B) = A∧B → False). On applique ∨E sur ¬A∨¬B :
- branche ¬A : (Γ,¬A ⊢ ¬A) et (Γ,¬A ⊢ A par ∧E-g) donnent Γ,¬A ⊢ False (→E) ;
- branche ¬B : symétrique, avec ∧E-d.

On conclut Γ ⊢ False, puis deux →I.

## Ex. 2 (vérifié avec `ocaml`)

1. `let twice = fun f -> fun x -> f (f x)`
2. `twice : ('a -> 'a) -> 'a -> 'a` ; `compose : ('a -> 'b) -> ('c -> 'a) -> 'c -> 'b` ; `flip : ('a -> 'b -> 'c) -> 'b -> 'a -> 'c`. Pour twice, `f` est appliquée à `x`, puis à `f x`, donc son entrée et sa sortie ont le même type.
3. (2 × 3) × 3 = **18**
4. (4 × 10) + 1 = **41**
5. `flip (-) 1 10 = (-) 10 1` = **9**
6. **4**. On a `twice twice f = twice (twice f)` : on applique (twice f), qui applique f deux fois, deux fois de suite, donc f est appliquée 4 fois. 0 + 4 = 4.
7. `fold_right` donne 10 − (20 − 100) = **90**, tandis que `fold_left` donne (100 − 10) − 20 = **70**. La soustraction n'est pas associative, donc l'ordre de combinaison compte.

## Ex. 3

1. `map_nil : map f [] = []` et `map_cons : map f (h :: t) = f h :: map f t`. Les deux sont des conséquences **immédiates** de la définition (un cas du `match`) : `reflexivity`.
2. map S [1; 2] = S 1 :: map S [2] (map_cons) = S 1 :: S 2 :: map S [] (map_cons) = S 1 :: S 2 :: [] (map_nil) = [2; 3].
3. Rocq :
```coq
induction l as [| h t IH].
- reflexivity.
- rewrite map_cons 2!length_cons IH. reflexivity.
```
Papier : voir les exercices corrigés, C4.
4. Papier : voir les exercices corrigés, C5. Le cas de base est [] : map f ([] ++ l₂) = map f l₂ (app_nil_l), et map f [] ++ map f l₂ = [] ++ map f l₂ (map_nil) = map f l₂ (app_nil_l).
5. Rocq :
```coq
induction l1 as [| h t IH].
- reflexivity.
- rewrite app_cons_l. simpl. destruct (p h).
  + rewrite IH. reflexivity.         (* S (count p t + count p l2) = S (count p t) + count p l2 *)
  + exact IH.
```
La tactique est **`destruct (p h)`**, qui traite les cas `true` et `false` du `if`. Remarque : dans le cas `true`, après `rewrite IH`, les deux membres sont égaux **par calcul** (add_succ_l), et `reflexivity` conclut.

## Ex. 4

1. Induction sur t.
- **emptyTree** : mirror(mirror emptyTree) = mirror emptyTree = emptyTree (définition de mirror, deux fois).
- **node l k r**, avec IHl et IHr :
  mirror(mirror(node l k r)) = mirror(node (mirror r) k (mirror l)) (déf.) = node (mirror(mirror l)) k (mirror(mirror r)) (déf.) = node l k r (IHl, IHr) ∎
2. Rocq :
```coq
induction t as [| l IHl k r IHr].
- reflexivity.
- simpl. rewrite IHl IHr.
  (* but : sum r + k + sum l = sum l + k + sum r *)
  rewrite (add_comm (sum r + k)).   (* sum l + (sum r + k) = ... *)
  rewrite (add_comm (sum r) k).     (* sum l + (k + sum r) = ... *)
  rewrite add_assoc. reflexivity.
```

## Ex. 5

1.
```
                           Γ ⊢ even n
 ────────── even0       ───────────────── evenSS
 Γ ⊢ even 0             Γ ⊢ even (S (S n))
```

2. Terme : `exact (evenSS 2 (evenSS 0 even0)).` Tactiques : `apply evenSS. apply evenSS. exact even0.` Arbre :
```
 ────────── even0
  ⊢ even 0
 ────────── evenSS
  ⊢ even 2
 ────────── evenSS
  ⊢ even 4
```

3.
```coq
Lemma even_double (n : nat) : even (double n).
Proof. induction n as [| p IH]. - exact even0. - simpl. apply evenSS. exact IH. Qed.
```
On a `double (S p) = S (S (double p))`, ce qui est exactement la forme de evenSS.

4. On fait l'induction **sur la preuve `Hn : even n`** (et non sur n !) :
```coq
Lemma even_add (n m : nat) : even n -> even m -> even (n + m).
Proof.
  intros Hn Hm. induction Hn as [| k Hk IH].
  - exact Hm.                       (* 0 + m = m par calcul *)
  - simpl. apply evenSS. exact IH.  (* S (S k) + m = S (S (k + m)) *)
Qed.
```

5.
```coq
Lemma even_evenb (n : nat) : even n -> evenb n = true.
Proof. intros H. induction H as [| k Hk IH]. - reflexivity. - simpl. exact IH. Qed.

Lemma not_even_1 : ~ even 1.
Proof. intros H. apply even_evenb in H. simpl in H. discriminate H. Qed.
```
