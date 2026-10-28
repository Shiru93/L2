# Programmation fonctionnelle 2 : le cours expliqué

> OCaml + preuves formelles en Rocq (anciennement Coq).
> Écrit à partir des CM1 à CM12 de P. Rousselin (2026), du résumé de mi-parcours, des TD 1 à 11, des TP et des deux partiels 2026.
> Toutes les preuves Rocq de ce fichier ont été **compilées** (Coq 8.16 + ssreflect).

---

## 0. Organisation et notation

- Partiel 1 (3 h, papier) en mars, partiel 2 (3 h, papier) en mai, seconde chance (3 h) en juin.
- Note : **N = max(Pa2, (EvC + Pa1 + 2·Pa2) / 4)**. Le partiel 2 peut donc tout rattraper.
- Si N < 12 : seconde chance S, et N' = max(N, S, (EvC + 3S)/4).
- **Les deux partiels 2026 avaient la même structure**. Il faut donc s'y entraîner en priorité :
  1. **Logique (12 pts)** : 3 lemmes, chacun prouvé de **3 façons** (terme de preuve avec `exact`, tactiques, arbre de déduction naturelle).
  2. **Typage / fonctions** (OCaml au P1) ou **arbres** (P2) : environ 13 pts.
  3. **Entiers / induction** (P1) ou **prédicat inductif** (P2) : environ 13-14 pts.
  4. **Listes** (P1) : environ 10 pts, avec des **« preuves papier très détaillées »**.

---

## 1. OCaml : les bases fonctionnelles

### 1.1 Types variants et filtrage (`match`)

```ocaml
type number = Float of float | Int of int | Error      (* 3 constructeurs *)
type point = Point of float * float                    (* 1 constructeur *)

let is_float n = match n with
  | Float _ -> true
  | _ -> false

let symm p = match p with Point (x, y) -> Point (-. x, -. y)
let fst (Point (x, _)) = x       (* motif « irréfutable » : un seul constructeur *)
```

- Les constructeurs commencent par une **Majuscule**.
- Le `match` fait deux choses à la fois : il **raisonne par cas** sur le constructeur utilisé, et il **lie** les arguments à des variables.

### 1.2 Fonctions = valeurs, curryfication

```ocaml
let proj1 x y = x            (* sucre pour : let proj1 = fun x -> fun y -> x *)
(* val proj1 : 'a -> 'b -> 'a   à lire 'a -> ('b -> 'a) *)
```

- La flèche est **associative à droite** : `'a -> 'b -> 'c` se lit `'a -> ('b -> 'c)`.
- L'application est **associative à gauche** : `f x y` se lit `(f x) y`.
- **Application partielle** : `(+) 3` est la fonction `fun y -> 3 + y`.
- **Curryfiée** : `'a -> 'b -> 'c`. **Non curryfiée** (prend un couple) : `'a * 'b -> 'c`.

```ocaml
let curry f x y = f (x, y)       (* ('a * 'b -> 'c) -> 'a -> 'b -> 'c *)
let uncurry f (x, y) = f x y     (* ('a -> 'b -> 'c) -> 'a * 'b -> 'c *)
```

### 1.3 Polymorphisme (généricité)

Les variables de type `'a`, `'b` apparaissent quand rien ne contraint le type. Le type `'a -> 'a` se lit « pour tout type α, α → α ».

### 1.4 Méthode pour TROUVER LE TYPE d'une fonction (tombe à chaque partiel)

Exemple : `let dup f x = f x x`.
1. On nomme les types des paramètres : `f : τf`, `x : τx`.
2. `f x x` : f est appliquée à deux arguments, donc `τf = τx -> τ1 -> τ2`. Le second argument est encore `x`, donc `τ1 = τx`.
3. Le résultat de `dup` est celui de `f x x`, c'est-à-dire `τ2`.
4. On renomme : `τx = 'a`, `τ2 = 'b`, et on obtient **`dup : ('a -> 'a -> 'b) -> 'a -> 'b`**.

Autres exemples à connaître (vérifiés avec `ocaml`) :

| Définition | Type |
|---|---|
| `let const c x = c` | `'a -> 'b -> 'a` |
| `let flip f x y = f y x` | `('a -> 'b -> 'c) -> 'b -> 'a -> 'c` |
| `let compose f g x = f (g x)` | `('a -> 'b) -> ('c -> 'a) -> 'c -> 'b` |
| `let twice f x = f (f x)` | `('a -> 'a) -> 'a -> 'a` |
| `let ( \|> ) x f = f x` | `'a -> ('a -> 'b) -> 'b` |
| `let ( @@ ) f x = f x` | `('a -> 'b) -> 'a -> 'b` |

### 1.5 Méthode pour ÉVALUER pas à pas

On remplace les paramètres par les arguments (**β-réduction**), un pas à la fois :

```
dup (const (fun x -> x + 1)) 42
= (const (fun x -> x + 1)) 42 42        (* définition de dup *)
= (fun x -> x + 1) 42                   (* const c _ = c, appliqué à 42 *)
= 43
```

### 1.6 Égalité en OCaml

- `=` est l'égalité **structurelle** (même constructeur, arguments égaux), et `<>` est sa négation. Elle renvoie un `bool`.
- Elle **échoue sur les fonctions** : `(fun x -> x) = (fun y -> y)` lève une exception.
- `==` et `!=` testent l'égalité **physique** : à ne pas utiliser dans ce cours.

### 1.7 Fonctions d'ordre supérieur sur les listes (CM12, TD11)

```ocaml
let rec map f l = match l with [] -> [] | h :: t -> f h :: map f t
(* ('a -> 'b) -> 'a list -> 'b list *)

let rec filter p l = match l with
  | [] -> []
  | h :: t -> if p h then h :: filter p t else filter p t
(* ('a -> bool) -> 'a list -> 'a list *)

let rec fold_right f l accu = match l with
  | [] -> accu
  | a :: l -> f a (fold_right f l accu)
(* ('a -> 'b -> 'b) -> 'a list -> 'b -> 'b *)

let rec fold_left f accu l = match l with
  | [] -> accu
  | a :: l -> fold_left f (f accu a) l
(* ('a -> 'b -> 'a) -> 'a -> 'b list -> 'a *)
```

- `fold_right f [a; b; c] acc = f a (f b (f c acc))` : on combine **depuis la droite**.
- `fold_left f acc [a; b; c] = f (f (f acc a) b) c` : on combine **depuis la gauche** (récursion terminale).
- Exemples : `fold_right (-) [10; 20] 100 = 10 - (20 - 100) = 90`, mais `fold_left (-) 100 [10; 20] = (100 - 10) - 20 = 70`.

**Opérateurs de composition** :
- `x |> f` vaut `f x` (associatif à gauche) : `[1;2;3] |> List.map (fun x -> x*x) |> List.filter (fun x -> x > 1)` donne `[4; 9]`.
- `f @@ x` vaut `f x` (associatif à droite).

---

## 2. Rocq : premiers pas

### 2.1 Le vocabulaire

- **Vernaculaire** : les commandes qui modifient l'environnement global. Elles commencent par une Majuscule et finissent par un point : `Inductive`, `Definition`, `Fixpoint`, `Lemma`, `Check`, `Compute`, `Print`.
- **Gallina** : le langage des termes (`fun`, `match … with … end`, application).
- **Tactiques** : les commandes entre `Proof.` et `Qed.`.

```coq
Inductive bool := true | false.
Definition negb (b : bool) : bool := match b with true => false | false => true end.
Fixpoint add (n m : nat) := match n with 0 => m | S p => S (add p m) end.
```

- `Definition` sert pour les définitions non récursives, `Fixpoint` pour les récursives (comme `let rec`).
- `match … with … end` : **le `end` est obligatoire**, et les flèches s'écrivent `=>`.
- Arguments implicites : `{A : Type}` veut dire que Rocq devine A. `@f` force à tout donner explicitement.

### 2.2 Premières tactiques (semaine 1)

| Tactique | Effet |
|---|---|
| `reflexivity` | ferme un but `a = a`, **à calcul près** |
| `simpl` | calcule (réduit) autant que possible dans le but |
| `destruct b` | preuve **par cas** sur les constructeurs de b |
| `rewrite H` | remplace le membre gauche de l'égalité H par son membre droit |
| `t1; t2` | applique t2 à **tous** les sous-buts produits par t1 |

```coq
Lemma negb_involutive (b : bool) : negb (negb b) = b.
Proof. destruct b; reflexivity. Qed.
```

---

## 3. Curry-Howard : prouver, c'est programmer

### 3.1 L'idée centrale

En Rocq, **une proposition est un type** (de sorte `Prop`), et **une preuve de A est un terme de type A**.

| Logique | Type Rocq | Prouver (introduction) | Utiliser (élimination) |
|---|---|---|---|
| A → B | `A -> B` (type des fonctions) | `fun hA => …` / `intros hA` | `h hA` / `apply h` |
| A ∧ B | `and A B`, constructeur `conj hA hB` | `conj hA hB` / `split` | `match h with conj hA hB => …` / `destruct h as [hA hB]` |
| A ∨ B | `or A B`, constructeurs `or_introl`, `or_intror` | `or_introl hA` / `left` | `match h with or_introl hA => … \| or_intror hB => … end` / `destruct h as [hA \| hB]` |
| Vrai | `True`, constructeur `I` | `exact I` | (inutile) |
| Faux | `False`, **aucun** constructeur | (impossible) | `exfalso`, `destruct h`, `False_ind P h` |
| ¬A | `~ A`, défini comme `A -> False` | `intros hA` (le but devient `False`) | `apply hna` (le but devient `A`) |
| ∀x:T, P x | `forall x : T, P x` (fonction **dépendante**) | `fun x => …` / `intros x` | `h t` / `specialize (h t)` / `apply h` |
| ∃x:T, P x | `ex P`, constructeur `ex_intro x hP` | `exists t` | `destruct h as [x hP]` |

```coq
Inductive and (A B : Prop) : Prop := conj (hA : A) (hB : B).
Inductive or (A B : Prop) : Prop := or_introl (hA : A) | or_intror (hB : B).
Inductive True : Prop := I.
Inductive False : Prop := .
```

### 3.2 Exemple complet, prouvé de 3 façons : `A ∧ B → B ∧ A`

**a) Terme de preuve (programmation fonctionnelle)** :
```coq
Lemma and_comm (A B : Prop) : A /\ B -> B /\ A.
Proof. exact (fun h => match h with conj hA hB => conj hB hA end). Qed.
```

**b) Tactiques** :
```coq
Proof.
  intros h.
  destruct h as [hA hB].
  split.
  - exact hB.
  - exact hA.
Qed.
```

**c) Arbre de déduction naturelle** (on écrit de bas en haut, la conclusion en bas) :
```
 ───────────── Ax          ───────────── Ax
  A∧B ⊢ A∧B                 A∧B ⊢ A∧B
 ───────────── ∧E-d        ───────────── ∧E-g
   A∧B ⊢ B                   A∧B ⊢ A
 ───────────────────────────────────── ∧I
              A∧B ⊢ B∧A
 ───────────────────────────────────── →I
              ⊢ A∧B → B∧A
```

### 3.3 Les règles de déduction naturelle (fournies en annexe au partiel)

```
(Ax)   Γ, A ⊢ A

(∧I)   Γ ⊢ A    Γ ⊢ B        (∧E-g)  Γ ⊢ A∧B      (∧E-d)  Γ ⊢ A∧B
       ──────────────                ───────              ───────
          Γ ⊢ A∧B                     Γ ⊢ A                Γ ⊢ B

(∨I-g)  Γ ⊢ A       (∨I-d)  Γ ⊢ B        (∨E)  Γ ⊢ A∨B    Γ,A ⊢ P    Γ,B ⊢ P
       ───────             ───────              ─────────────────────────────
       Γ ⊢ A∨B             Γ ⊢ A∨B                          Γ ⊢ P

(→I)   Γ, A ⊢ B       (→E)  Γ ⊢ A→B    Γ ⊢ A
       ─────────            ────────────────
       Γ ⊢ A→B                   Γ ⊢ B

(∀I)   Γ, x:T ⊢ P            (∀E)  Γ ⊢ ∀x:T, P    Γ ⊢ t:T
       ────────────                ──────────────────────
       Γ ⊢ ∀x:T, P                      Γ ⊢ P{x/t}
```

**Correspondance avec les tactiques** : `intros` ↔ →I et ∀I ; `apply` ↔ →E ; `split` ↔ ∧I ; `destruct h as [..]` sur un ∧ ↔ ∧E ; `left` et `right` ↔ ∨I ; `destruct h as [..|..]` sur un ∨ ↔ ∨E ; `exact h` sur une hypothèse ↔ Ax.

### 3.4 Curryfication logique (TD3, partiel 1 ex. 1.3)

`A -> B -> C` et `A /\ B -> C` sont **équivalents**. Les preuves sont exactement `curry` et `uncurry` :

```coq
Lemma curry_t (A B C : Prop) : (A /\ B -> C) -> A -> B -> C.
Proof. exact (fun h hA hB => h (conj hA hB)). Qed.

Lemma uncurry_t (A B C : Prop) : (A -> B -> C) -> A /\ B -> C.
Proof. exact (fun h '(conj hA hB) => h hA hB). Qed.   (* motif irréfutable avec ' *)
```

### 3.5 False et la négation (semaine 3)

- `False` n'a **aucun** constructeur. Un `destruct` sur une preuve de `False` produit donc **0 cas**, et le but est prouvé (*ex falso quodlibet*).
- `exfalso` remplace le but courant par `False`.
- `~ A` est **défini** comme `A -> False`. `unfold not` permet de le voir.

```coq
Lemma or_not (A B : Prop) : A \/ B -> ~ A -> B.
Proof.
  intros h hna. destruct h as [hA | hB].
  - exfalso. apply hna. exact hA.        (* hna : A -> False *)
  - exact hB.
Qed.
(* terme : fun h hna => match h with
                       | or_introl hA => False_ind B (hna hA)
                       | or_intror hB => hB end *)
```

### 3.6 Pour tout, types dépendants, il existe (semaine 4)

En Rocq, les types sont des termes : on peut donc **quantifier sur des types**.

```coq
Definition id (A : Type) : A -> A := fun x => x.
Check id.            (* forall A : Type, A -> A *)
```

- `A -> B` n'est qu'une **notation** pour `forall _ : A, B`, quand B ne dépend pas de l'argument.
- **Prouver** un `forall` : `intros x` (« soit x »). **L'utiliser** : lui donner un argument.

```coq
Lemma forall_and (P Q : nat -> Prop) : (forall x, P x /\ Q x) -> forall x, P x.
Proof. intros h x. specialize (h x) as [hP _]. exact hP. Qed.
```

- **`specialize (h t)`** : instancie h en t, **dans le contexte** (raisonnement vers l'avant).
- **Il existe** : `Inductive ex (A : Type) (P : A -> Prop) : Prop := ex_intro (x : A) (h : P x).`

```coq
Lemma ex_exple : exists n : nat, n + 2 = 5.
Proof. exists 3. reflexivity. Qed.

Lemma ex_use (P Q : nat -> Prop) : (exists x, P x /\ Q x) -> exists x, P x.
Proof. intros [x [hP hQ]]. exists x. exact hP. Qed.   (* intro pattern imbriqué *)
```

---

## 4. Types récursifs, Fixpoint et induction (semaine 5)

```coq
Inductive nat : Set := O : nat | S : nat -> nat.        (* 3 = S (S (S O)) *)
Inductive list (A : Type) : Type := nil : list A | cons : A -> list A -> list A.
(* notations : [] pour nil, h :: t pour cons h t, [1; 2; 3] *)

Fixpoint add (n m : nat) := match n with 0 => m | S p => S (add p m) end.
Fixpoint app {A : Type} (l1 l2 : list A) :=
  match l1 with [] => l2 | h :: t => h :: (app t l2) end.        (* notation ++ *)
Fixpoint length {A : Type} (l : list A) :=
  match l with [] => 0 | _ :: t => S (length t) end.
```

> 🧠 **Comment écrire un Fixpoint** : se demander « si je connais le résultat pour q (resp. p), comment je le construis pour h :: q (resp. S p) ? »

### 4.1 La tactique `induction`

C'est un `destruct` qui ajoute une **hypothèse d'induction (IH)** pour chaque argument récursif.

```coq
Lemma add_0_r (n : nat) : n + 0 = n.
Proof.
  induction n as [| p IH].
  - reflexivity.                      (* 0 + 0 = 0 : se calcule *)
  - simpl. rewrite IH. reflexivity.   (* S p + 0 = S (p + 0) = S p *)
Qed.
```

Le motif `as [| p IH]` signifie :
- **avant** le `|`, le cas `O`, qui n'a pas d'argument ;
- **après** le `|`, le cas `S p`, avec l'hypothèse d'induction `IH`.

Pour une liste : `as [| h t IH]`.

### 4.2 Pourquoi `0 + n = n` est gratuit, mais pas `n + 0 = n`

`add` fait un `match` sur son **premier** argument :
- `0 + n` se réduit directement en `n` (par calcul) ;
- `n + 0` est bloqué tant qu'on ne sait pas si n vaut `0` ou `S p`, d'où l'induction.

| Lemme | Preuve |
|---|---|
| `add_0_l : 0 + n = n` | `reflexivity` (calcul) |
| `add_succ_l : S n + m = S (n + m)` | `reflexivity` (calcul) |
| `add_0_r : n + 0 = n` | **induction** |
| `add_succ_r : n + S m = S (n + m)` | **induction** |
| `add_comm : n + m = m + n` | induction, en utilisant `add_0_r` et `add_succ_r` |

Même chose pour les listes : `app_nil_l` et `app_cons_l` sont gratuits, mais `app_nil_r : l ++ [] = l` demande une induction.

### 4.3 Les « preuves papier très détaillées » (CM6 : très demandé au partiel)

On justifie **chaque** égalité par le nom d'une règle. Les règles de base sont les cas des `match` de la définition :

```
add_0_l    : 0 + n = n                    app_nil_l   : [] ++ l = l
add_succ_l : S n + m = S (n + m)          app_cons_l  : (h :: t) ++ l = h :: (t ++ l)
length_nil : length [] = 0                length_cons : length (h :: t) = S (length t)
```

**Modèle à recopier** (`length_app`) :

> *On raisonne par induction sur l₁.*
>
> **Cas l₁ = [].** D'un côté, length([] ++ l₂) = length l₂ (app_nil_l). De l'autre, length [] + length l₂ = 0 + length l₂ (length_nil) = length l₂ (add_0_l).
>
> **Cas l₁ = h :: t**, où t vérifie **(IH)** : length(t ++ l₂) = length t + length l₂.
> D'un côté :
> length((h :: t) ++ l₂) = length(h :: (t ++ l₂)) (app_cons_l) = S(length(t ++ l₂)) (length_cons) = S(length t + length l₂) (IH).
> De l'autre :
> length(h :: t) + length l₂ = S(length t) + length l₂ (length_cons) = S(length t + length l₂) (add_succ_l).
> Les deux côtés sont égaux. ∎

> 💡 **Stratégie « par les deux bouts »** : on réécrit **chaque côté** séparément avec les règles, de gauche à droite, jusqu'à obtenir le même terme.

La même preuve en Rocq, avec des réécritures explicites (ssreflect) :
```coq
Lemma length_app {A : Type} (l1 l2 : list A) : length (l1 ++ l2) = length l1 + length l2.
Proof.
  induction l1 as [| h t IH].
  - reflexivity.
  - rewrite app_cons_l 2!length_cons IH. reflexivity.   (* 2!r = r au plus 2 fois *)
Qed.
```

### 4.4 Généraliser l'hypothèse d'induction : `induction n in m |- *`

Quand l'énoncé contient **une autre variable qui change** dans les appels récursifs (accumulateur, fonction qui décrémente les deux arguments…), l'IH doit rester **quantifiée** sur cette variable :

```coq
Fixpoint rev_append {A} (l1 l2 : list A) :=
  match l1 with [] => l2 | h :: t => rev_append t (h :: l2) end.
(* Pour prouver length (rev_append l1 l2) = length l1 + length l2,
   l'IH doit valoir pour TOUT l2, car l'appel récursif est fait avec h :: l2. *)
Lemma length_rev_append {A} (l1 : list A) :
  forall l2, length (rev_append l1 l2) = length l1 + length l2.
```

Soit on énonce le lemme avec `forall l2` **et on ne fait pas `intros l2` avant l'induction**, soit on écrit `induction l1 as [| h t IH] in l2 |- *`.

> ⚠️ **Piège classique** : faire `intros n m. induction n.` fixe m, et l'IH devient trop faible.

### 4.5 Le principe d'induction est une fonction récursive

```coq
Fixpoint nat_ind (P : nat -> Prop) (h0 : P 0)
         (hered : forall k, P k -> P (S k)) (n : nat) : P n :=
  match n with 0 => h0 | S p => hered p (nat_ind P h0 hered p) end.
```

Rocq le génère automatiquement à chaque `Inductive` (nom : `type_ind`), et c'est lui qu'utilise la tactique `induction`.

---

## 5. L'égalité, `rewrite`, `injection`, `discriminate` (CM6)

### 5.1 L'égalité en Rocq

```coq
Inductive eq {A : Type} (x : A) : A -> Prop := eq_refl : x = x.
```

C'est la **plus petite relation réflexive**. `reflexivity` revient à faire `exact eq_refl`, à **calcul près** (`1 + 1 = 2` passe).

### 5.2 `rewrite` en détail

- `rewrite H` : remplace le **membre gauche** de H par le **membre droit**.
- `rewrite -H` : de droite à gauche (syntaxe ssreflect).
- `rewrite H1 H2 H3` : enchaîne les réécritures.
- `rewrite 2!H` : au plus 2 fois ; `rewrite !H` : autant que possible.
- `rewrite (add_comm 2 n)` : on **précise les arguments** pour réécrire exactement le bon sous-terme.
- `rewrite H in H'` : réécrit dans l'hypothèse H'.
- Si H est une implication `P -> a = b`, `rewrite H` ajoute un sous-but P.

### 5.3 Injectivité des constructeurs : `injection`

`S n = S m` implique `n = m`, et `h1 :: t1 = h2 :: t2` implique `h1 = h2` et `t1 = t2`.

```coq
Lemma ex1_3 (l1 l2 : list nat) (n : nat) : 1 :: 2 :: l1 = 1 :: n :: l2 -> 2 = n /\ l1 = l2.
Proof. intros H. injection H as Hn Hl. split; assumption. Qed.
```

*Pourquoi c'est vrai* : on peut définir `pred` (resp. `tl`, `hd`), qui « défont » le constructeur. Alors `n = pred (S n) = pred (S m) = m`.

### 5.4 Constructeurs différents : `discriminate`

`0 = S n`, `[] = h :: t`, `true = false` sont **impossibles**. Si H est une telle égalité, `discriminate H` prouve **n'importe quel** but.

```coq
Lemma ex2_2 (n : nat) : 2 + n <> 1.
Proof. intros H. discriminate H. Qed.  (* 2 + n se calcule en S (S n) ; puis S n = 0 après simplification *)
```

> ⚠️ **`n + 2 <> 1` : `discriminate` ÉCHOUE**, car `n + 2` ne se calcule pas (match sur n). Il faut d'abord `rewrite add_comm in H`.

*Pourquoi c'est vrai* : on définit `is_succ n := match n with S _ => True | 0 => False end`. Si `1 = 0`, alors `True = is_succ 1 = is_succ 0 = False`.

### 5.5 Utiliser `discriminate` pour éliminer des cas impossibles (TD6)

```coq
Lemma add_eq_0 (n m : nat) : n + m = 0 -> n = 0 /\ m = 0.
Proof.
  destruct n as [| p].
  - intros H. split. + reflexivity. + exact H.
  - intros H. discriminate H.          (* S p + m = S (p + m) <> 0 *)
Qed.
```

---

## 6. Arbres et entiers binaires (CM8, CM9, TD7, TD8)

### 6.1 Arbres binaires

```coq
Inductive btree (A : Type) := emptyTree | node (l : btree A) (k : A) (r : btree A).
Inductive sbtree (A : Type) := leaf (k : A) | snode (l : sbtree A) (k : A) (r : sbtree A).  (* stricts *)
```

**Deux arguments récursifs, donc DEUX hypothèses d'induction** :

```coq
Lemma numNodes_mirror {A : Type} (t : btree A) : numNodes (mirror t) = numNodes t.
Proof.
  induction t as [| l IHl k r IHr].
  - reflexivity.
  - simpl. rewrite IHl IHr. rewrite (Nat.add_comm (numNodes r)). reflexivity.
Qed.
```

Le motif `as [| l IHl k r IHr]` suit **l'ordre des arguments du constructeur** `node l k r`, en ajoutant une IH juste après chaque argument récursif.

### 6.2 La tactique `lia`

Elle résout l'arithmétique **linéaire** sur les entiers. Elle est **interdite sauf mention contraire** : au partiel, on fait les réécritures à la main.

### 6.3 Entiers binaires `positive`, `N`, `Z`

```coq
Inductive positive := xI (p : positive) | xO (p : positive) | xH.
(* xH = 1 ; xO p = 2p ; xI p = 2p + 1.  Les bits se lisent « à l'envers » : xI (xO (xI xH)) = 13 *)
Inductive N := N0 | Npos (p : positive).
Inductive Z := Z0 | Zpos (p : positive) | Zneg (p : positive).
```

- On commence à 1 (et non à 0) pour avoir une **représentation unique**.
- `succ` sur `positive` **n'est pas un constructeur** : pas de `discriminate` ni d'`injection` gratuits. Il faut faire un `destruct p` pour calculer.

---

## 7. Prédicats inductifs (CM9, CM10, CM11, TD9, TD10, partiel 2)

### 7.1 Définition par règles d'inférence

```coq
Inductive even : nat -> Prop :=
| even0 : even 0
| evenSS (n : nat) : even n -> even (S (S n)).
```

```
                                Γ ⊢ even n
 ────────── (even0)          ───────────────── (evenSS)
  Γ ⊢ even 0                  Γ ⊢ even (S (S n))
```

**Prouver** une instance : on applique les règles **vers l'arrière**.
```coq
Lemma even4 : even 4.
Proof. apply evenSS. apply evenSS. exact even0. Qed.
(* terme : evenSS 2 (evenSS 0 even0) *)
```

Ou **vers l'avant** : `specialize even0 as H. apply evenSS in H. apply evenSS in H. exact H.`

### 7.2 Minimalité : l'induction sur une PREUVE

Le prédicat est le **plus petit** qui vérifie les règles. On peut donc raisonner par induction sur `H : even n`, avec un cas par règle :

```coq
Lemma even_add (n m : nat) : even n -> even m -> even (n + m).
Proof.
  intros Hn Hm. induction Hn as [| k Hk IH].
  - exact Hm.                          (* 0 + m = m *)
  - simpl. apply evenSS. exact IH.     (* S (S k) + m = S (S (k + m)) *)
Qed.
```

### 7.3 Prédicats du cours à connaître

```coq
Inductive le (n : nat) : nat -> Prop :=               (* n <= m *)
| le_n : le n n
| le_S (m : nat) : le n m -> le n (S m).

Inductive sorted : list nat -> Prop :=
| nil_sorted : sorted []
| one_sorted (x : nat) : sorted [x]
| cons_sorted (h1 h2 : nat) (t : list nat) :
    sorted (h2 :: t) -> h1 <= h2 -> sorted (h1 :: h2 :: t).

Inductive Permutation {A : Type} : list A -> list A -> Prop :=
| perm_nil : Permutation [] []
| perm_skip (x : A) (l l' : list A) : Permutation l l' -> Permutation (x :: l) (x :: l')
| perm_swap (x y : A) (l : list A) : Permutation (y :: x :: l) (x :: y :: l)
| perm_trans (l l' l'' : list A) :
    Permutation l l' -> Permutation l' l'' -> Permutation l l''.
```

**Induction sur une permutation** : 4 cas, avec une IH par prémisse récursive :
```coq
Lemma Perm_length {A : Type} (l1 l2 : list A) : Permutation l1 l2 -> length l1 = length l2.
Proof.
  intros H. induction H as [| x l l' H IH | x y l | l l' l'' H1 IH1 H2 IH2].
  - reflexivity.
  - simpl. rewrite IH. reflexivity.
  - reflexivity.
  - rewrite IH1 IH2. reflexivity.
Qed.
```

### 7.4 `apply` : vers l'arrière, vers l'avant, unification (CM11)

- `apply h` (**arrière**) : si h : A → B et que le but est B, le but devient A.
- `apply h in H` (**avant**) : si H : A et h : A → B, alors H devient B. Attention, l'ancienne H est **perdue**. Pour la garder : `apply h in H as H'`.
- **Unification** : Rocq devine les arguments d'un lemme en comparant **sa conclusion** avec le but. S'il manque une variable qui n'apparaît pas dans la conclusion (« Unable to find an instance for the variable n »), on la donne : `apply (add_eq_reg_l 3)` ou `apply (le_trans _ (b * b))`.

---

## 8. bool contre Prop, réflexion (CM10, TD9, TD10)

| | `le : nat -> nat -> Prop` | `leb : nat -> nat -> bool` |
|---|---|---|
| Définition | inductive (règles) | Fixpoint (calcul) |
| Prouver `2 <= 5` | à la main (`apply le_S` …) | `reflexivity` (calcul) |
| Utilisable dans un `if` | non | **oui** |
| Tiers exclu | pas gratuit | gratuit (`destruct (n <=? m)`) |

**Réflexion** : on prouve les deux sens, et on peut ensuite passer de l'un à l'autre.
```coq
Lemma le_leb (n m : nat) : n <= m -> (n <=? m) = true.
Lemma leb_le (n m : nat) : (n <=? m) = true -> n <= m.
```

**Applications** :
```coq
Lemma exple : 100 <= 200.
Proof. apply leb_le. reflexivity. Qed.                (* preuve PAR CALCUL *)

Lemma le_decidable (n m : nat) : n <= m \/ ~ n <= m.
Proof.
  destruct (n <=? m) eqn:E.                           (* E garde l'égalité *)
  - left. apply leb_le. exact E.
  - right. intros H. apply le_leb in H. rewrite E in H. discriminate H.
Qed.
```

> 💡 **`destruct (expr) eqn:E`** : on fait un raisonnement par cas sur la **valeur d'une expression**, et E retient `expr = true` (ou `= false`).

**Exemple : l'égalité booléenne sur nat** (TD9, vérifié) :
```coq
Fixpoint eqb (n m : nat) : bool :=
  match n, m with
  | 0, 0 => true
  | S p, S q => eqb p q
  | _, _ => false
  end.

Lemma eqb_eq (n m : nat) : eqb n m = true -> n = m.
Proof.
  induction n as [| p IH] in m |- *.               (* IH valable pour tout m ! *)
  - destruct m as [| q]. + reflexivity. + intros H. discriminate H.
  - destruct m as [| q]. + intros H. discriminate H.
    + simpl. intros H. rewrite (IH q H). reflexivity.
Qed.
```

**Philosophie** : pour **trier** une liste, on a besoin de calculer (`leb`). Pour **spécifier** qu'elle est triée, on utilise une propriété (`sorted`, `le`). La réflexion fait le lien entre les deux.

---

## 9. Ordre supérieur en Rocq (CM12)

```coq
Fixpoint map {A B : Type} (f : A -> B) (l : list A) :=
  match l with [] => [] | h :: t => f h :: map f t end.

Lemma map_map {A B C : Type} (f : B -> C) (g : A -> B) (l : list A) :
  map f (map g l) = map (fun x => f (g x)) l.
Proof. induction l as [| h t IHt]. - reflexivity. - simpl. rewrite IHt. reflexivity. Qed.

Lemma filter_filter {A : Type} (p q : A -> bool) (l : list A) :
  filter p (filter q l) = filter (fun x => p x && q x) l.
Proof.
  induction l as [| h t IHt].
  - reflexivity.
  - simpl; destruct (q h); simpl; destruct (p h); rewrite IHt; reflexivity.
Qed.
```

> 💡 Quand la fonction contient un `if p h`, on fait **`destruct (p h)`** pour traiter les deux cas.

---

## 10. Toutes les tactiques du semestre

| Semaine | Tactiques |
|---|---|
| 1 | `exact`, `destruct`, `simpl`, `reflexivity`, `rewrite`, `;` |
| 2 | `destruct h as [hA hB]` / `[hA \| hB]`, `split`, `left`, `right`, `intros`, `apply`, `assumption` |
| 3 | `destruct` d'une preuve de `False`, `exfalso`, `unfold` (pour `~`) |
| 4 | `specialize`, `exists`, `destruct` d'un `exists` |
| 5 | `induction … as [...]`, `rewrite -H`, `rewrite n!H` |
| 6 | `injection`, `discriminate` |
| 8-9 | `induction … in x \|- *`, `try`, `lia` (si autorisé), `replace … with … by lia` |
| 10-11 | `apply … in`, `destruct … eqn:E`, `induction H` sur un prédicat inductif |
