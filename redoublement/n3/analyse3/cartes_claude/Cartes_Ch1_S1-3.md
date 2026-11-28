# Analyse 3 : flashcards du chapitre 1, §1-3

Tirées de `cours/1_Chapitre1_Rappels.md`, §1 à §3 (entiers et rationnels, ordre et borne supérieure, les réels).

**53 cartes.** Lis la question, réponds dans ta tête, puis clique dessus pour voir la réponse.

| Section | Cartes |
|---|---|
| [§1 Entiers et rationnels](#1-entiers-et-rationnels) | 12 |
| [§2 Relations d'ordre et borne supérieure](#2-relations-dordre-et-borne-supérieure) | 30 |
| [§3 Le corps des réels](#3-le-corps-des-réels) | 11 |


---

## §1 Entiers et rationnels


### , tableau

<details><summary><b>1.</b> Dans ℕ, ℤ, ℚ : lequel est le premier où tout élément a un opposé −a ?</summary>

> ℤ (dans ℕ, 1 n'a pas d'opposé)

</details>

<details><summary><b>2.</b> Dans ℕ, ℤ, ℚ : lequel est le premier où tout a ≠ 0 a un inverse 1/a ?</summary>

> ℚ (dans ℤ, 2 n'a pas d'inverse)

</details>


### Vocabulaire

<details><summary><b>3.</b> Définition d'un groupe (G,*) ?</summary>

> Loi associative, élément neutre, tout élément a un symétrique

</details>

<details><summary><b>4.</b> Que veut dire « abélien » pour un groupe ?</summary>

> Commutatif

</details>

<details><summary><b>5.</b> Définition d'un anneau (A,+,×) ?</summary>

> (A,+) groupe abélien, × associative avec neutre, distributive sur +

</details>

<details><summary><b>6.</b> Définition d'un corps ?</summary>

> Anneau commutatif où tout élément non nul est inversible

</details>


### Conclusion

<details><summary><b>7.</b> Quelle structure a (ℤ,+,×) ?</summary>

> Anneau commutatif (pas un corps)

</details>

<details><summary><b>8.</b> Quelle structure a (ℚ,+,×) ?</summary>

> Corps commutatif

</details>


### Construction

<details><summary><b>9.</b> Quand a/b = c/d dans ℚ ?</summary>

> ad = bc

</details>


### Vocabulaire

<details><summary><b>10.</b> Comment s'appelle : loi associative, neutre, tout élément a un symétrique ?</summary>

> Un groupe

</details>

<details><summary><b>11.</b> Comment s'appelle : (A,+) groupe abélien, × associative avec neutre, distributive sur + ?</summary>

> Un anneau

</details>

<details><summary><b>12.</b> Comment s'appelle : anneau commutatif où tout élément non nul est inversible ?</summary>

> Un corps

</details>


---

## §2 Relations d'ordre et borne supérieure


### Relations d'ordre et borne supérieure

<details><summary><b>13.</b> Relation d'ordre : combien de propriétés ?</summary>

> 3

</details>

<details><summary><b>14.</b> Relation d'ordre, propriété 1 ?</summary>

> Réflexive : ∀x, x ≤ x

</details>

<details><summary><b>15.</b> Relation d'ordre, propriété 2 ?</summary>

> Antisymétrique

</details>

<details><summary><b>16.</b> Relation d'ordre, propriété 3 ?</summary>

> Transitive : x ≤ y et y ≤ z ⇒ x ≤ z

</details>

<details><summary><b>17.</b> Énoncé de l'antisymétrie ?</summary>

> x ≤ y et y ≤ x ⇒ x = y

</details>

<details><summary><b>18.</b> Quand une relation d'ordre est-elle totale ?</summary>

> ∀x,y, x ≤ y ou y ≤ x

</details>


### ⚠️

<details><summary><b>19.</b> Pourquoi la divisibilité n'est pas un ordre sur ℤ ?</summary>

> 2 | −2 et −2 | 2 mais 2 ≠ −2 : antisymétrie fausse

</details>


### Exemples

<details><summary><b>20.</b> Pourquoi ⊂ sur P({1,2}) n'est pas un ordre total ?</summary>

> Ni {1} ⊂ {2} ni {2} ⊂ {1} : ordre partiel

</details>


### Relations d'ordre et borne supérieure

<details><summary><b>21.</b> Définition : y ∈ E est un majorant de F ?</summary>

> ∀x ∈ F, x ≤ y (y n'a pas besoin d'être dans F)

</details>

<details><summary><b>22.</b> Qu'est-ce que le max de F ?</summary>

> Un majorant de F qui appartient à F

</details>

<details><summary><b>23.</b> Exemple du cours d'ensemble majoré sans max ?</summary>

> B = {x ∈ ℚ : 0 ≤ x &lt; 2}

</details>


### ✍️

<details><summary><b>24.</b> Technique pour montrer que B = {x∈ℚ : 0≤x&lt;2} n'a pas de max ?</summary>

> Technique du milieu : (m+2)/2 est dans B et &gt; m

</details>


### Relations d'ordre et borne supérieure

<details><summary><b>25.</b> Propriété (a) de ℕ (bon ordre) ?</summary>

> Toute partie non vide de ℕ a un plus petit élément

</details>

<details><summary><b>26.</b> Propriété (b) de ℤ ?</summary>

> Toute partie non vide majorée de ℤ a un plus grand élément

</details>

<details><summary><b>27.</b> Définition de sup F ?</summary>

> Le plus petit des majorants de F

</details>

<details><summary><b>28.</b> Définition de inf F ?</summary>

> Le plus grand des minorants de F

</details>


### Caractérisation

<details><summary><b>29.</b> Caractérisation de m = sup F, point 1 ?</summary>

> ∀x ∈ F, x ≤ m

</details>

<details><summary><b>30.</b> Caractérisation de m = sup F, point 2 ?</summary>

> ∀ε &gt; 0, ∃x ∈ F, x &gt; m − ε

</details>

<details><summary><b>31.</b> Caractérisation de m = inf F, point 2 ?</summary>

> ∀ε &gt; 0, ∃x ∈ F, x &lt; m + ε

</details>


### Relations d'ordre et borne supérieure

<details><summary><b>32.</b> Si sup F ∈ F, qu'est-ce que c'est ?</summary>

> Le max de F

</details>

<details><summary><b>33.</b> Propriété de la borne supérieure pour (E,≤) ?</summary>

> Toute partie non vide et majorée admet une borne sup dans E

</details>

<details><summary><b>34.</b> Ensemble du cours montrant que ℚ n'a pas la propriété de la borne sup ?</summary>

> C = {x ∈ ℚ : x ≥ 0 et x² &lt; 2}

</details>


### ✍️

<details><summary><b>35.</b> Preuve √2 ∉ ℚ : on part de quoi ?</summary>

> m = a/b avec a, b premiers entre eux, donc a² = 2b²

</details>


### Relations d'ordre et borne supérieure

<details><summary><b>36.</b> Comment prouver « a² pair ⇒ a pair » ?</summary>

> Contraposée : a = 2k+1 ⇒ a² = 4k²+4k+1 impair

</details>

<details><summary><b>37.</b> Comment s'appelle un y tel que ∀x ∈ F, x ≤ y ?</summary>

> Un majorant de F

</details>

<details><summary><b>38.</b> Comment s'appelle un majorant de F qui appartient à F ?</summary>

> Le max (plus grand élément) de F

</details>

<details><summary><b>39.</b> Comment s'appelle le plus petit des majorants de F ?</summary>

> sup F (borne supérieure)

</details>

<details><summary><b>40.</b> Comment s'appelle le plus grand des minorants de F ?</summary>

> inf F (borne inférieure)

</details>

<details><summary><b>41.</b> <i>Complète :</i> sup F = le plus petit des <code>_____</code>.</summary>

> sup F = le plus petit des **majorants**.

</details>

<details><summary><b>42.</b> <i>Complète :</i> Toute partie non vide de ℕ a un <code>_____</code> : principe du <code>_____</code>, équivalent à la récurrence.</summary>

> Toute partie non vide de ℕ a un **plus petit élément** : principe du **bon ordre**, équivalent à la récurrence.

</details>


---

## §3 Le corps des réels


### (admis)

<details><summary><b>43.</b> Définition axiomatique de ℝ ?</summary>

> Corps commutatif totalement ordonné, contenant ℚ, avec la propriété de la borne sup

</details>


### Le corps des réels

<details><summary><b>44.</b> Énoncé de la propriété d'Archimède ?</summary>

> ∀a&gt;0, ∀b&gt;0, ∃n ∈ ℕ, na &gt; b

</details>

<details><summary><b>45.</b> Conséquence d'Archimède utilisée dans les preuves en ε ?</summary>

> ∀ε&gt;0, ∃n, 1/n &lt; ε

</details>

<details><summary><b>46.</b> Définition de la partie entière E(x) = ⌊x⌋ ?</summary>

> L'unique entier n tel que n ≤ x &lt; n+1

</details>


### ⚠️

<details><summary><b>47.</b> ⌊−0,5⌋ = ?</summary>

> −1 (pas 0)

</details>


### Le corps des réels

<details><summary><b>48.</b> Encadrement utile de ⌊x⌋ ?</summary>

> x − 1 &lt; ⌊x⌋ ≤ x

</details>

<details><summary><b>49.</b> Définition de ⌈x⌉ ?</summary>

> L'unique entier avec x ≤ ⌈x⌉ &lt; x+1

</details>

<details><summary><b>50.</b> Dans ℝ̄ = ℝ ∪ {−∞,+∞}, quelles parties ont un sup ?</summary>

> Toute partie non vide (sup = +∞ si non majorée)

</details>

<details><summary><b>51.</b> Autre nom de l'intervalle fermé [a,b] ?</summary>

> Segment

</details>

<details><summary><b>52.</b> Comment s'appelle l'unique entier n tel que n ≤ x &lt; n+1 ?</summary>

> La partie entière E(x) = ⌊x⌋

</details>


### 💡

<details><summary><b>53.</b> <i>Complète :</i> ℝ = ℚ « sans <code>_____</code> » : tout vient de la propriété de la <code>_____</code>.</summary>

> ℝ = ℚ « sans **trous** » : tout vient de la propriété de la **borne supérieure**.

</details>


---

## Ce que le cours ne dit pas

- §2.3 (c) « partie non vide minorée de ℤ a un plus petit élément » : énoncée sans preuve.
- §3.1 : l'unicité de ℝ « à isomorphisme près » est admise, le mot *isomorphisme* n'est pas défini.
- Ce fichier `.md` est une **version expliquée** du cours. Pour la formulation exacte du prof, vérifie dans `Cours_L2_Outils_Math.pdf`, ch.1.


---

## Importer dans Anki

Les cartes sont aussi dans deux fichiers prêts à importer, à côté de celui-ci :

- [`Cartes_Ch1_S1-3_anki.txt`](Cartes_Ch1_S1-3_anki.txt) : les cartes question/réponse, à importer en type **Basique** ;
- [`Cartes_Ch1_S1-3_anki_trous.txt`](Cartes_Ch1_S1-3_anki_trous.txt) : les cartes à trous, à importer en type **Texte à trous**.

Dans Anki : **Fichier → Importer**, choisis le fichier, puis vérifie que le séparateur est **Tabulation** et le type de note.
