# Analyse 3 : flashcards du ch.1 §1-3

50 cartes simples + 3 cartes à trous, tirées de `cours/1_Chapitre1_Rappels.md` §1 à §3.5.

| # | Question | Réponse | Source |
|---|---|---|---|
| 1 | Dans ℕ, ℤ, ℚ : lequel est le premier où tout élément a un opposé −a ? | ℤ (dans ℕ, 1 n'a pas d'opposé) | §1, tableau |
| 2 | Dans ℕ, ℤ, ℚ : lequel est le premier où tout a ≠ 0 a un inverse 1/a ? | ℚ (dans ℤ, 2 n'a pas d'inverse) | §1, tableau |
| 3 | Définition d'un groupe (G,*) ? | Loi associative, élément neutre, tout élément a un symétrique | §1 Vocabulaire |
| 4 | Que veut dire « abélien » pour un groupe ? | Commutatif | §1 Vocabulaire |
| 5 | Définition d'un anneau (A,+,×) ? | (A,+) groupe abélien, × associative avec neutre, distributive sur + | §1 Vocabulaire |
| 6 | Définition d'un corps ? | Anneau commutatif où tout élément non nul est inversible | §1 Vocabulaire |
| 7 | Quelle structure a (ℤ,+,×) ? | Anneau commutatif (pas un corps) | §1 Conclusion |
| 8 | Quelle structure a (ℚ,+,×) ? | Corps commutatif | §1 Conclusion |
| 9 | Quand a/b = c/d dans ℚ ? | ad = bc | §1 Construction |
| 10 | Relation d'ordre : combien de propriétés ? | 3 | §2.1 |
| 11 | Relation d'ordre, propriété 1 ? | Réflexive : ∀x, x ≤ x | §2.1 |
| 12 | Relation d'ordre, propriété 2 ? | Antisymétrique | §2.1 |
| 13 | Relation d'ordre, propriété 3 ? | Transitive : x ≤ y et y ≤ z ⇒ x ≤ z | §2.1 |
| 14 | Énoncé de l'antisymétrie ? | x ≤ y et y ≤ x ⇒ x = y | §2.1 |
| 15 | Quand une relation d'ordre est-elle totale ? | ∀x,y, x ≤ y ou y ≤ x | §2.1 |
| 16 | Pourquoi la divisibilité n'est pas un ordre sur ℤ ? | 2 ∣ −2 et −2 ∣ 2 mais 2 ≠ −2 : antisymétrie fausse | §2.1 ⚠️ |
| 17 | Pourquoi ⊂ sur P({1,2}) n'est pas un ordre total ? | Ni {1} ⊂ {2} ni {2} ⊂ {1} : ordre partiel | §2.1 Exemples |
| 18 | Définition : y ∈ E est un majorant de F ? | ∀x ∈ F, x ≤ y (y n'a pas besoin d'être dans F) | §2.2 |
| 19 | Qu'est-ce que le max de F ? | Un majorant de F qui appartient à F | §2.2 |
| 20 | Exemple du cours d'ensemble majoré sans max ? | B = {x ∈ ℚ : 0 ≤ x < 2} | §2.2 |
| 21 | Technique pour montrer que B = {x∈ℚ : 0≤x<2} n'a pas de max ? | Technique du milieu : (m+2)/2 est dans B et > m | §2.2 ✍️ |
| 22 | Propriété (a) de ℕ (bon ordre) ? | Toute partie non vide de ℕ a un plus petit élément | §2.3 |
| 23 | Propriété (b) de ℤ ? | Toute partie non vide majorée de ℤ a un plus grand élément | §2.3 |
| 24 | Définition de sup F ? | Le plus petit des majorants de F | §2.4 |
| 25 | Définition de inf F ? | Le plus grand des minorants de F | §2.4 |
| 26 | Caractérisation de m = sup F, point 1 ? | ∀x ∈ F, x ≤ m | §2.4 Caractérisation |
| 27 | Caractérisation de m = sup F, point 2 ? | ∀ε > 0, ∃x ∈ F, x > m − ε | §2.4 Caractérisation |
| 28 | Caractérisation de m = inf F, point 2 ? | ∀ε > 0, ∃x ∈ F, x < m + ε | §2.4 Caractérisation |
| 29 | Si sup F ∈ F, qu'est-ce que c'est ? | Le max de F | §2.4 |
| 30 | Propriété de la borne supérieure pour (E,≤) ? | Toute partie non vide et majorée admet une borne sup dans E | §2.5 |
| 31 | Ensemble du cours montrant que ℚ n'a pas la propriété de la borne sup ? | C = {x ∈ ℚ : x ≥ 0 et x² < 2} | §2.5 |
| 32 | Preuve √2 ∉ ℚ : on part de quoi ? | m = a/b avec a, b premiers entre eux, donc a² = 2b² | §2.5 ✍️ |
| 33 | Comment prouver « a² pair ⇒ a pair » ? | Contraposée : a = 2k+1 ⇒ a² = 4k²+4k+1 impair | §2.5 |
| 34 | Définition axiomatique de ℝ ? | Corps commutatif totalement ordonné, contenant ℚ, avec la propriété de la borne sup | §3.1 (admis) |
| 35 | Énoncé de la propriété d'Archimède ? | ∀a>0, ∀b>0, ∃n ∈ ℕ, na > b | §3.2 |
| 36 | Conséquence d'Archimède utilisée dans les preuves en ε ? | ∀ε>0, ∃n, 1/n < ε | §3.2 |
| 37 | Définition de la partie entière E(x) = ⌊x⌋ ? | L'unique entier n tel que n ≤ x < n+1 | §3.3 |
| 38 | ⌊−0,5⌋ = ? | −1 (pas 0) | §3.3 ⚠️ |
| 39 | Encadrement utile de ⌊x⌋ ? | x − 1 < ⌊x⌋ ≤ x | §3.3 |
| 40 | Définition de ⌈x⌉ ? | L'unique entier avec x ≤ ⌈x⌉ < x+1 | §3.3 |
| 41 | Dans ℝ̄ = ℝ ∪ {−∞,+∞}, quelles parties ont un sup ? | Toute partie non vide (sup = +∞ si non majorée) | §3.4 |
| 42 | Autre nom de l'intervalle fermé [a,b] ? | Segment | §3.5 |
| 43 | Comment s'appelle : loi associative, neutre, tout élément a un symétrique ? | Un groupe | §1 Vocabulaire |
| 44 | Comment s'appelle : (A,+) groupe abélien, × associative avec neutre, distributive sur + ? | Un anneau | §1 Vocabulaire |
| 45 | Comment s'appelle : anneau commutatif où tout élément non nul est inversible ? | Un corps | §1 Vocabulaire |
| 46 | Comment s'appelle un y tel que ∀x ∈ F, x ≤ y ? | Un majorant de F | §2.2 |
| 47 | Comment s'appelle un majorant de F qui appartient à F ? | Le max (plus grand élément) de F | §2.2 |
| 48 | Comment s'appelle le plus petit des majorants de F ? | sup F (borne supérieure) | §2.4 |
| 49 | Comment s'appelle le plus grand des minorants de F ? | inf F (borne inférieure) | §2.4 |
| 50 | Comment s'appelle l'unique entier n tel que n ≤ x < n+1 ? | La partie entière E(x) = ⌊x⌋ | §3.3 |
| 51 | sup F = le plus petit des [majorants]. | *(carte à trous)* | §2.4 |
| 52 | Toute partie non vide de ℕ a un [plus petit élément] : principe du [bon ordre], équivalent à la récurrence. | *(carte à trous)* | §2.3 |
| 53 | ℝ = ℚ « sans [trous] » : tout vient de la propriété de la [borne supérieure]. | *(carte à trous)* | §3.1 💡 |

## Import dans Anki

Fichier → Importer, séparateur **Tabulation**. Premier bloc en type **Basique**, second en type **Texte à trous** (Cloze). Coche « Autoriser le HTML ».

```
Dans ℕ, ℤ, ℚ : lequel est le premier où tout élément a un opposé −a ?	ℤ (dans ℕ, 1 n'a pas d'opposé)	§1, tableau
Dans ℕ, ℤ, ℚ : lequel est le premier où tout a ≠ 0 a un inverse 1/a ?	ℚ (dans ℤ, 2 n'a pas d'inverse)	§1, tableau
Définition d'un groupe (G,*) ?	Loi associative, élément neutre, tout élément a un symétrique	§1 Vocabulaire
Que veut dire « abélien » pour un groupe ?	Commutatif	§1 Vocabulaire
Définition d'un anneau (A,+,×) ?	(A,+) groupe abélien, × associative avec neutre, distributive sur +	§1 Vocabulaire
Définition d'un corps ?	Anneau commutatif où tout élément non nul est inversible	§1 Vocabulaire
Quelle structure a (ℤ,+,×) ?	Anneau commutatif (pas un corps)	§1 Conclusion
Quelle structure a (ℚ,+,×) ?	Corps commutatif	§1 Conclusion
Quand a/b = c/d dans ℚ ?	ad = bc	§1 Construction
Relation d'ordre : combien de propriétés ?	3	§2.1
Relation d'ordre, propriété 1 ?	Réflexive : ∀x, x ≤ x	§2.1
Relation d'ordre, propriété 2 ?	Antisymétrique	§2.1
Relation d'ordre, propriété 3 ?	Transitive : x ≤ y et y ≤ z ⇒ x ≤ z	§2.1
Énoncé de l'antisymétrie ?	x ≤ y et y ≤ x ⇒ x = y	§2.1
Quand une relation d'ordre est-elle totale ?	∀x,y, x ≤ y ou y ≤ x	§2.1
Pourquoi la divisibilité n'est pas un ordre sur ℤ ?	2 | −2 et −2 | 2 mais 2 ≠ −2 : antisymétrie fausse	§2.1 ⚠️
Pourquoi ⊂ sur P({1,2}) n'est pas un ordre total ?	Ni {1} ⊂ {2} ni {2} ⊂ {1} : ordre partiel	§2.1 Exemples
Définition : y ∈ E est un majorant de F ?	∀x ∈ F, x ≤ y (y n'a pas besoin d'être dans F)	§2.2
Qu'est-ce que le max de F ?	Un majorant de F qui appartient à F	§2.2
Exemple du cours d'ensemble majoré sans max ?	B = {x ∈ ℚ : 0 ≤ x < 2}	§2.2
Technique pour montrer que B = {x∈ℚ : 0≤x<2} n'a pas de max ?	Technique du milieu : (m+2)/2 est dans B et > m	§2.2 ✍️
Propriété (a) de ℕ (bon ordre) ?	Toute partie non vide de ℕ a un plus petit élément	§2.3
Propriété (b) de ℤ ?	Toute partie non vide majorée de ℤ a un plus grand élément	§2.3
Définition de sup F ?	Le plus petit des majorants de F	§2.4
Définition de inf F ?	Le plus grand des minorants de F	§2.4
Caractérisation de m = sup F, point 1 ?	∀x ∈ F, x ≤ m	§2.4 Caractérisation
Caractérisation de m = sup F, point 2 ?	∀ε > 0, ∃x ∈ F, x > m − ε	§2.4 Caractérisation
Caractérisation de m = inf F, point 2 ?	∀ε > 0, ∃x ∈ F, x < m + ε	§2.4 Caractérisation
Si sup F ∈ F, qu'est-ce que c'est ?	Le max de F	§2.4
Propriété de la borne supérieure pour (E,≤) ?	Toute partie non vide et majorée admet une borne sup dans E	§2.5
Ensemble du cours montrant que ℚ n'a pas la propriété de la borne sup ?	C = {x ∈ ℚ : x ≥ 0 et x² < 2}	§2.5
Preuve √2 ∉ ℚ : on part de quoi ?	m = a/b avec a, b premiers entre eux, donc a² = 2b²	§2.5 ✍️
Comment prouver « a² pair ⇒ a pair » ?	Contraposée : a = 2k+1 ⇒ a² = 4k²+4k+1 impair	§2.5
Définition axiomatique de ℝ ?	Corps commutatif totalement ordonné, contenant ℚ, avec la propriété de la borne sup	§3.1 (admis)
Énoncé de la propriété d'Archimède ?	∀a>0, ∀b>0, ∃n ∈ ℕ, na > b	§3.2
Conséquence d'Archimède utilisée dans les preuves en ε ?	∀ε>0, ∃n, 1/n < ε	§3.2
Définition de la partie entière E(x) = ⌊x⌋ ?	L'unique entier n tel que n ≤ x < n+1	§3.3
⌊−0,5⌋ = ?	−1 (pas 0)	§3.3 ⚠️
Encadrement utile de ⌊x⌋ ?	x − 1 < ⌊x⌋ ≤ x	§3.3
Définition de ⌈x⌉ ?	L'unique entier avec x ≤ ⌈x⌉ < x+1	§3.3
Dans ℝ̄ = ℝ ∪ {−∞,+∞}, quelles parties ont un sup ?	Toute partie non vide (sup = +∞ si non majorée)	§3.4
Autre nom de l'intervalle fermé [a,b] ?	Segment	§3.5
Comment s'appelle : loi associative, neutre, tout élément a un symétrique ?	Un groupe	§1 Vocabulaire
Comment s'appelle : (A,+) groupe abélien, × associative avec neutre, distributive sur + ?	Un anneau	§1 Vocabulaire
Comment s'appelle : anneau commutatif où tout élément non nul est inversible ?	Un corps	§1 Vocabulaire
Comment s'appelle un y tel que ∀x ∈ F, x ≤ y ?	Un majorant de F	§2.2
Comment s'appelle un majorant de F qui appartient à F ?	Le max (plus grand élément) de F	§2.2
Comment s'appelle le plus petit des majorants de F ?	sup F (borne supérieure)	§2.4
Comment s'appelle le plus grand des minorants de F ?	inf F (borne inférieure)	§2.4
Comment s'appelle l'unique entier n tel que n ≤ x < n+1 ?	La partie entière E(x) = ⌊x⌋	§3.3
```

```
sup F = le plus petit des {{c1::majorants}}.	§2.4
Toute partie non vide de ℕ a un {{c1::plus petit élément}} : principe du {{c2::bon ordre}}, équivalent à la récurrence.	§2.3
ℝ = ℚ « sans {{c1::trous}} » : tout vient de la propriété de la {{c2::borne supérieure}}.	§3.1 💡
```

## Ce que le matériel ne dit pas

- §2.3 (c) « partie non vide minorée de ℤ a un plus petit élément » : énoncée sans preuve.
- §3.1 : l'unicité de ℝ « à isomorphisme près » est admise, le mot *isomorphisme* n'est pas défini.
- Ce fichier `.md` est une **version expliquée** du cours. Pour la formulation exacte du prof, vérifie dans `Cours_L2_Outils_Math.pdf`, ch.1.
