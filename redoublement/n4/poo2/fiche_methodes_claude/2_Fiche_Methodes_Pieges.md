# POO2 : fiche de révision (méthodes et pièges)

> La fiche à relire la veille et le matin du partiel.

---

## 🧠 1. Chaque pattern en une ligne

| Pattern | Catégorie | Problème | Solution en une phrase |
|---|---|---|---|
| **Iterator** | comportement | parcourir sans connaître la structure | un objet `Iterator<E>` (`hasNext` / `next`) ; la classe est `Iterable<E>` |
| **Singleton** | création | une seule instance | constructeur `private` + `static final` instance + accès public |
| **Enum** | création | un nombre fixe d'instances connues | `enum` avec attributs `final` et constructeur privé |
| **Strategy** | comportement | plusieurs algorithmes interchangeables | interface de stratégie + **attribut** de ce type + **délégation** |
| **Decorator** | structurel | ajouter des fonctionnalités dynamiquement | même interface que l'objet décoré + **attribut** vers lui + délégation + « petit plus » |
| **Observer** | comportement | prévenir automatiquement des objets d'un changement | le sujet a une liste d'observateurs et appelle `miseAJour` sur chacun |
| **Command** | comportement | une action en tant qu'objet | interface `Command { void execute(); }` |
| **Builder** | création | trop de paramètres, souvent optionnels | classe builder : obligatoires dans le constructeur, optionnels par méthodes qui renvoient `this`, puis `build()` |
| **MVC** | architecture | séparer données, affichage et logique | Model (données), View (interaction), Controller (commandes) |

## 🔑 2. Les 3 principes (à citer dans chaque justification)
1. **Isoler ce qui varie** dans des classes dédiées.
2. **Programmer pour l'interface**, pas pour l'implémentation.
3. **Composition plutôt qu'héritage** (Effective Java, item 18).

---

## 🛠️ 3. Squelettes à savoir écrire en 2 minutes

### Iterator sur un tableau
```java
public class XIterator<E> implements Iterator<E> {
    private final E[] tab; private int index;
    public XIterator(E[] tab) { this.tab = tab; index = 0; }
    public boolean hasNext() { return index < tab.length; }
    public E next() { if (!hasNext()) throw new NoSuchElementException(); return tab[index++]; }
}
```

### Iterator qui filtre (décorateur)
Attributs : `supportIter`, `predicate`, `nextFound`, `nextElt`.
- `findNext()` cherche le prochain élément valide et le **stocke** ;
- le constructeur appelle `findNext()` ;
- `hasNext()` renvoie `nextFound` ;
- `next()` : on sauvegarde `nextElt`, on rappelle `findNext()`, puis on renvoie l'élément sauvegardé.

### Iterator qui transforme (décorateur)
`hasNext()` délègue ; `next()` renvoie `func.apply(iter.next())`.

### Singleton
```java
public class S {
    public static final S INSTANCE = new S();
    private S() { }
}
```

### Strategy
```java
public interface Strat { R calcule(…); }
public class Client {
    private Strat s;
    public Client(Strat s) { this.s = s; }
    public void setStrat(Strat s) { this.s = s; }
    public R faire(…) { return s.calcule(…); }
}
```

### Decorator
```java
public class Deco implements I {
    private final I decore;
    public Deco(I d) { decore = d; }
    public T m() { return /* petit plus */ decore.m(); }
}
```

### Builder (classe imbriquée)
```java
public class X {
    private final A a; private final B b;
    private X(Builder bd) { a = bd.a; b = bd.b; }
    public static Builder builder(A a) { return new Builder(a); }
    public static class Builder {
        private final A a; private B b = DEFAUT;
        private Builder(A a) { this.a = Objects.requireNonNull(a); }
        public Builder b(B v) { /* vérif */ b = v; return this; }
        public X build() { return new X(this); }
    }
}
```

### Stream
```java
source.stream()                     // ou Stream.of(tab)
      .filter(x -> …)
      .map(x -> …)
      .flatMap(x -> x.stream())
      .toList();                    // count(), max(cmp).orElse(null), anyMatch(p), collect(toMap(k, v))
```

---

## 🧭 4. Méthode pour une question de conception (« quel pattern utiliser ? justifier »)

1. **Repérer le mot-clé** de l'énoncé :
   - « parcourir » → Iterator ;
   - « une seule instance » → Singleton ;
   - « plusieurs façons de calculer / choisir » → Strategy ;
   - « ajouter dynamiquement », « combiner », « sans modifier la classe », « envelopper » → Decorator ;
   - « beaucoup de paramètres optionnels » → Builder ;
   - « prévenir quand ça change » → Observer ;
   - « actions de l'utilisateur » → Command.
2. Nommer **la catégorie** du pattern.
3. Dire **quel principe** il respecte (isoler ce qui varie / composition).
4. Donner **la structure** : quelles classes et interfaces, quel attribut, qui délègue à qui.
5. Écrire le code **minimal** : ne jamais réimplémenter ce qu'on peut **déléguer**.

---

## ⚠️ 5. Les pièges

1. `next()` sans `hasNext()` vérifié : lever **`NoSuchElementException`**.
2. Dans un itérateur filtrant, **ne pas** chercher le suivant dans `hasNext()` en consommant l'itérateur décoré à chaque appel. Il faut stocker l'élément « en avance ».
3. Ne **pas** utiliser `nextElt == null` comme marqueur de fin (les éléments peuvent être `null`) : utiliser un booléen.
4. Un **décorateur ne recode jamais** la logique de l'objet décoré : il **délègue**.
5. `UnmodifiableCollection` (partiel 2026) : **ne pas** redéfinir `equals` et `hashCode` (l'énoncé le précise) ; `iterator()` doit renvoyer un **itérateur protégé** (sinon on peut faire `remove()` par l'itérateur).
6. Singleton : oublier le constructeur **`private`** enlève tout l'intérêt du pattern.
7. Enum : attributs **`final`**, constructeur **privé** (implicitement), et `;` après la dernière constante si l'enum a des attributs.
8. Builder : valeurs par défaut **dans le builder** ; méthodes qui **renvoient `this`** ; constructeur de la classe construite **non public**.
9. Stream : **une seule utilisation** ; rien ne se calcule sans opération terminale ; `max` renvoie un **`Optional`**.
10. Lambda : **uniquement** pour une interface **fonctionnelle** (une seule méthode abstraite).
11. Comparator : `(o1, o2) -> o1.getPoids() - o2.getPoids()` pour l'ordre croissant ; on inverse o1 et o2 pour l'ordre décroissant.
12. Génériques : `Iterator<? extends E>` pour une source, `Predicate<? super E>` et `Function<? super T, ? extends R>` pour les fonctions (règle **PECS**).
13. MVC : **le Model n'affiche jamais rien**, et la View ne connaît ni le Model ni le Controller.
14. `StrategieMaxPredicate` (TD4) : avec `int max = 0;` et `count > max`, la méthode renvoie `null` si aucune voisine n'a d'objet satisfaisant le prédicat, **alors qu'il existe des voisines**. Pour respecter la spécification (« la Piece renvoyée est une voisine »), initialiser `max = -1`.

---

## 📋 6. Les exceptions (« utiliser correctement les exceptions » est évalué)

| Cas | Exception |
|---|---|
| plus d'élément (`next`) | `NoSuchElementException` |
| opération non supportée | `UnsupportedOperationException` |
| argument `null` interdit | `NullPointerException` (`Objects.requireNonNull(x)`) |
| argument hors domaine | `IllegalArgumentException` |
| objet dans un mauvais état | `IllegalStateException` |
