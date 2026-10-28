# POO2 : les design patterns expliqués

> Écrit à partir des CM de M. Champesme (2026), des TD/TP 1 à 6 (Iterator/Enum, Strategy, Decorator, Stream, MVC/Command, Builder) et du partiel de mai 2026.
> **Tout le code Java de ce fichier a été compilé et exécuté** (javac), et les sorties indiquées en commentaire sont les vraies.

---

## 0. Organisation

- 1h30 de CM, 1h30 de TD et 1h30 de TP par semaine. Le fil rouge des exercices est le **jeu Zork** (pièces, objets, joueur).
- Note : **SUP((D + Pa1 + 2·Pa2) / 4, Pa2)**, où D est la note de devoir (TP noté). Le partiel 2 peut tout rattraper.
- Programme : Iterator, Singleton/Enum, Strategy + lambdas, Decorator, (P1), Stream, Observer, héritage contre composition, MVC + Command, Builder, (P2).

---

## 1. Pourquoi des design patterns ?

Un logiciel **évolue** : nouveaux besoins, bibliothèques qui changent ou disparaissent. On veut **minimiser le coût des changements**.

### Les 3 grands principes (à citer dans les justifications)

1. **Isoler ce qui varie** : mettre le code susceptible de changer dans des classes spécifiques, pour avoir peu de code à modifier, au même endroit.
2. **Programmer pour une interface (un contrat), pas pour une implémentation** : `List<E> l = …` plutôt que `ArrayList<E> l = …`.
3. **Préférer la composition à l'héritage** (Effective Java, item 18).

### Qu'est-ce qu'un design pattern ?

Un nom, une **catégorie**, un **problème**, une **solution** (structure des classes et rôle de chacune), un exemple et une **applicabilité** (quand l'utiliser ou non).

| Catégorie | Rôle | Patterns vus |
|---|---|---|
| **Création** | gérer la création des instances | Singleton (Enum), **Builder**, (Factory) |
| **Structurel** | composer des classes en structures plus grandes, ajouter des fonctionnalités dynamiquement | **Decorator** |
| **Comportement** | encapsuler un algorithme ou un comportement dans une classe | **Iterator**, **Strategy**, **Command**, **Observer** |

---

## 2. Le pattern Iterator (comportement)

### 2.1 Le problème

```java
for (int i = 0; i < uneListe.size(); i++) { … uneListe.get(i) … }
```

- Sur une `LinkedList`, `get(i)` coûte O(i), donc la boucle coûte **O(n²)**.
- Sur un `Set`, il n'y a **pas** de `get(i)` du tout.

**Solution** : une abstraction qui **cache la manière d'accéder à l'élément suivant**.

### 2.2 Les interfaces

```java
public interface Iterator<E> {
    boolean hasNext();     // reste-t-il un élément ?
    E next();              // renvoie l'élément suivant ET avance
    default void remove() { throw new UnsupportedOperationException(); }  // optionnelle
}

public interface Iterable<E> {
    Iterator<E> iterator();
}
```

- **Toute classe `Iterable` peut être parcourue avec le for amélioré** (« foreach ») :
```java
for (String s : uneListe) { … }
// est traduit par le compilateur en :
Iterator<String> it = uneListe.iterator();
while (it.hasNext()) { String s = it.next(); … }
```
- Un itérateur **ne sert qu'une seule fois**.
- **Contrat de `next()`** : lever `NoSuchElementException` s'il n'y a plus d'élément.

### 2.3 Rendre une classe itérable

**Cas simple** : on délègue à la collection interne.
```java
public class Piece implements Iterable<ObjetZork> {
    private List<ObjetZork> lObj = new ArrayList<>();
    public Iterator<ObjetZork> iterator() { return lObj.iterator(); }
}
```

**Cas d'un tableau** : on écrit sa propre classe itérateur.
```java
public class ArrayIterator<E> implements Iterator<E> {
    private final E[] tab;
    private final int nbElts;
    private int index;            // position du prochain élément à renvoyer

    public ArrayIterator(E[] tab, int nbElts) { this.tab = tab; this.nbElts = nbElts; this.index = 0; }
    public ArrayIterator(E[] tab) { this(tab, tab.length); }

    @Override public boolean hasNext() { return index < nbElts; }

    @Override public E next() {
        if (!hasNext()) throw new NoSuchElementException();
        return tab[index++];
    }
}
```

### 2.4 Un itérateur qui filtre : l'astuce `findNext` (TD1 ex. 3)

**Invariant** : `index` pointe **toujours** sur le prochain élément valide (ou sur la fin).

```java
public class FilterNotNullIterator<E> implements Iterator<E> {
    private final E[] tab;
    private int index;

    public FilterNotNullIterator(E[] tab) { this.tab = tab; this.index = findNext(0); }

    private int findNext(int index) {               // 1er non-null à partir de index
        while (index < tab.length && tab[index] == null) index++;
        return index;
    }

    @Override public boolean hasNext() { return index < tab.length; }

    @Override public E next() {
        if (!hasNext()) throw new NoSuchElementException();
        E res = tab[index];
        index = findNext(index + 1);                // on avance jusqu'au suivant valide
        return res;
    }
}
// {null, "aa", null, null, "bb", "cc", null}  ->  :aa:bb:cc
```

> 💡 **Pourquoi chercher à l'avance ?** `hasNext()` doit pouvoir répondre **sans modifier l'état**. On peut l'appeler 10 fois de suite, la réponse doit rester la même.

### 2.5 `ListIterator<E>` (TD1 ex. 2)

C'est un itérateur bidirectionnel : `hasPrevious()`, `previous()`, `nextIndex()`, `previousIndex()`, ainsi que `set(e)`, `add(e)` et `remove()` (optionnelles). On l'obtient avec `listIterator()` ou `listIterator(int index)`.

---

## 3. Singleton et Enum (création)

### 3.1 Singleton

**Problème** : garantir qu'une classe n'a **qu'une seule instance**. C'est utile pour un objet sans état, comme un comparateur ou une stratégie.

**Recette** :
1. un attribut `static final` qui contient l'instance ;
2. un **constructeur `private`** (personne d'autre ne peut faire `new`) ;
3. un accès : un attribut `public static final`, **ou** une méthode `static getInstance()`.

```java
public class NameFunction implements Function<ObjetZork, String> {
    public static final NameFunction theInstance = new NameFunction();   // version « attribut public »
    private NameFunction() { }
    @Override public String apply(ObjetZork oz) { return oz.getNom(); }
}
// utilisation : NameFunction f = NameFunction.theInstance;

public class Singleton {                       // version « méthode », initialisation paresseuse
    private static Singleton theInstance;
    private Singleton() { }
    public static Singleton getInstance() {
        if (theInstance == null) theInstance = new Singleton();
        return theInstance;
    }
}
```

Pour interdire aussi le clonage : redéfinir `clone()` pour qu'elle lève `CloneNotSupportedException`.

### 3.2 Enum = « singleton à plusieurs instances »

Une `enum` Java est une classe dont les **seules** instances sont les constantes listées. Elle peut avoir des **attributs**, un **constructeur (forcément privé)** et des **méthodes**.

```java
public enum ObjetZork {
    EPEE("Epee", 50, true),
    PIZZA("Pizza", 5, true),
    TRESOR("Tresor", 70, true);            // ; obligatoire avant les attributs

    private final String nom;              // final : une enum doit être NON MODIFIABLE
    private final int poids;
    private final boolean estTransportable;

    private ObjetZork(String nom, int poids, boolean estTransportable) {
        this.nom = nom; this.poids = poids; this.estTransportable = estTransportable;
    }
    public String getNom() { return nom; }
    public int getPoids() { return poids; }
    public boolean estTransportable() { return estTransportable; }
}
```

Méthodes fournies gratuitement : `values()` (tableau de toutes les constantes), `valueOf("PIZZA")`, `name()`, `ordinal()`. On peut aussi les utiliser dans un `switch`, et avec `EnumMap` et `EnumSet`.

> ⚠️ **Une enum doit être non modifiable** (attributs `final`, pas de setter). Comme chaque constante est partagée par tout le programme, la modifier modifierait l'objet partout.

---

## 4. Strategy (comportement), interfaces fonctionnelles et lambdas

### 4.1 Le problème

Plusieurs versions d'un algorithme sont possibles pour une même fonctionnalité : trier par poids ou par nom, filtrer les non-null ou les transportables, choisir la prochaine pièce…

**Mauvaise solution** : une sous-classe par algorithme. Cela fait une explosion de classes, et on ne peut **pas changer d'algorithme pendant l'exécution**.

**Solution Strategy** : on **encapsule chaque algorithme dans une classe** qui implémente une interface commune. L'objet qui l'utilise garde un **attribut** de ce type d'interface et lui **délègue** le travail.

```java
public interface MovingStrategy { Location getLocation(); }

public class Gamer {
    private MovingStrategy myStrategy;                         // composition
    public Gamer(MovingStrategy s) { myStrategy = s; }         // choix à la création…
    public Location getRecommandation() { return myStrategy.getLocation(); }  // délégation
    public void eat() { if (!hasFood()) myStrategy = new FoodStrategy(…); }   // …ou en cours de jeu
}
```

L'exemple canonique est **`Comparator<E>`** : `liste.sort(new CompareWeight())`.

### 4.2 Strategy pour généraliser un itérateur filtrant (TD2)

`FilterNotNullIterator` et `FilterTransportableIterator` ne diffèrent **que par le test**. On extrait donc le test dans un `Predicate<E>`, et on obtient une seule classe `FilterArrayIterator<E>(E[] tab, Predicate<? super E> p)`.

```java
public class TestNotNull<E> implements Predicate<E> {
    @Override public boolean test(E e) { return e != null; }
}
```

### 4.3 Interfaces fonctionnelles

**Définition** : une interface qui a **une seule méthode abstraite** (en dehors des méthodes d'`Object`).

| Interface (`java.util.function`) | Méthode |
|---|---|
| `Predicate<T>` | `boolean test(T t)` |
| `Function<T, R>` | `R apply(T t)` |
| `UnaryOperator<T>` | `T apply(T t)` |
| `Supplier<T>` | `T get()` |
| `Consumer<T>` | `void accept(T t)` |
| `BiFunction<T, U, R>` | `R apply(T t, U u)` |
| `IntFunction<R>` | `R apply(int value)` |
| `Comparator<T>` (java.util) | `int compare(T o1, T o2)` |

### 4.4 Lambdas

Une lambda est réservée aux **interfaces fonctionnelles**, et doit rester **courte** (une expression simple).

```java
Comparator<ObjetZork> cmp = (o1, o2) -> o1.getPoids() - o2.getPoids();
Predicate<ObjetZork> p = oz -> oz != null && oz.estTransportable() && oz.getPoids() < 15;
lStr.sort((s1, s2) -> s1.length() - s2.length());     // ::z:aa:bb:cc:abcd:123456
Function<ObjetZork, String> f = ObjetZork::getNom;     // référence de méthode
```

Avant Java 8, on écrivait une **classe anonyme** : `new Comparator<ObjetZork>() { @Override public int compare(…) {…} };`

Exemples de Strategy dans la bibliothèque : `removeIf(Predicate)`, `replaceAll(UnaryOperator)`, `sort(Comparator)`, `toArray(IntFunction)`.

### 4.5 Rappel du contrat de `compare`

`compare(o1, o2)` renvoie un nombre **< 0** si o1 < o2, **0** si o1 = o2 et **> 0** si o1 > o2. Pour trier dans l'ordre inverse, on échange o1 et o2.

---

## 5. Decorator (structurel)

### 5.1 Le problème

On veut **ajouter dynamiquement** des fonctionnalités à un objet, sans créer une sous-classe par combinaison. Pour une pizzeria avec 10 ingrédients, il faudrait 2¹⁰ classes !

### 5.2 La structure (à savoir dessiner)

```
        «interface»
          Pizza  ◄──────────────────┐
       getDesc()                    │ (attribut : l'objet décoré)
       getPrice()                   │
        ▲        ▲                  │
        │        │                  │
  SimplePizza   PizzaDecorator ◆────┘
                     ▲
          ┌──────────┼───────────┐
   AvecOlives    AvecJambon   AvecOignons
```

Le décorateur **implémente la même interface** que l'objet décoré **et contient** une référence vers lui. Chaque méthode fait **son petit plus**, puis **délègue** le reste.

```java
public class PizzaAvecOlives implements Pizza {
    private final Pizza pizza;                     // la pizza décorée
    public PizzaAvecOlives(Pizza p) { pizza = p; }
    @Override public String getDesc() { return pizza.getDesc() + " avec olives"; }  // délègue + ajoute
    @Override public int getPrice() { return pizza.getPrice() + 2; }
}

Pizza p = new SimplePizza();
p = new PizzaAvecOlives(p);
p = new PizzaAvecJambon(p);
p = new PizzaAvecOignons(p);
// p.getDesc()  -> "Pizza de base avec olives avec jambon avec oignons"
// p.getPrice() -> 18
```

**Avantages** : le nombre de classes est égal au nombre d'ingrédients ; on peut **empiler** les décorateurs dans n'importe quel ordre, **pendant l'exécution**.

### 5.3 Décorateurs d'itérateurs (TD3 : TRÈS IMPORTANT)

**`FilterIterator<E>`** : il décore **n'importe quel** itérateur. Plus besoin d'une classe par structure de données.

```java
public class FilterIterator<E> implements Iterator<E> {
    private final Iterator<? extends E> supportIter;   // l'itérateur décoré
    private final Predicate<? super E> predicate;      // la stratégie de filtrage
    private boolean nextFound;
    private E nextElt;                                 // élément « en avance »

    public FilterIterator(Iterator<? extends E> iter, Predicate<? super E> p) {
        supportIter = iter;
        predicate = p;
        findNext();
    }

    private void findNext() {
        nextFound = false;
        while (!nextFound && supportIter.hasNext()) {
            E elt = supportIter.next();
            if (predicate.test(elt)) { nextElt = elt; nextFound = true; }
        }
    }

    @Override public boolean hasNext() { return nextFound; }

    @Override public E next() {
        if (!nextFound) throw new NoSuchElementException();
        E res = nextElt;
        findNext();
        return res;
    }
}
```

> 💡 On ne peut **pas** « regarder » le prochain élément d'un `Iterator` sans le consommer. Il faut donc le **stocker** (`nextElt`) avec un booléen `nextFound`. On ne peut pas utiliser `nextElt == null` comme marqueur, car l'élément pourrait valoir `null`.

**`MappingIterator<T, R>`** : il remplace chaque élément x par f(x).

```java
public class MappingIterator<T, R> implements Iterator<R> {
    private final Iterator<? extends T> iter;
    private final Function<? super T, ? extends R> func;
    public MappingIterator(Iterator<? extends T> it, Function<? super T, ? extends R> f) { iter = it; func = f; }
    @Override public boolean hasNext() { return iter.hasNext(); }
    @Override public R next() { return func.apply(iter.next()); }
}
```

**Combiner** les décorateurs (TD3 ex. 3) :
```java
Iterator<String> iterStr =
    new FilterIterator<>(
        new MappingIterator<>(new ArrayIterator<>(tabOz), NameFunction.theInstance),
        s -> s.startsWith("Pi"));
// :Pizza:Pistolet
```

### 5.4 Le décorateur du partiel 2026 : `UnmodifiableCollection<T>`

Les méthodes de **lecture** délèguent ; les méthodes de **modification** lèvent `UnsupportedOperationException` ; `iterator()` renvoie un itérateur **décoré** dont `remove()` est interdit. Voir le corrigé dans `n4/poo2/partiels/p2/`.

> ⚠️ C'est une **vue** : si la collection d'origine change, la vue voit le changement (vérifié : `base.add("c")` fait passer `ro.size()` à 3).

---

## 6. De la fabrique d'itérateurs aux Stream

### 6.1 La classe `Factory<E>` du cours

Elle enveloppe un itérateur et offre `filter` et `map`, qui renvoient une **nouvelle** Factory (chaînage) :

```java
Iterator<String> it = new Factory<ObjetZork>(lOz.iterator())
    .filter(oz -> oz.estTransportable())
    .filter(oz -> oz.getPoids() > 5)
    .map(oz -> oz.getNom())
    .filter(s -> s.startsWith("ab"))
    .iterator();
```

### 6.2 Stream : c'est la même idée, en beaucoup plus riche

**Créer** un stream :
- `collection.stream()` ;
- `Stream.of(tableau)` ou `Stream.of(a, b, c)` ;
- `Stream.of(Direction.values())`.

**Opérations intermédiaires** : elles renvoient un `Stream` et sont **paresseuses** (aucun calcul n'est fait tant qu'il n'y a pas d'opération terminale) :
- `filter(Predicate)`, `map(Function)`, `flatMap(Function<T, Stream<R>>)`, `sorted()`, `distinct()`, `limit(n)`, `mapToInt(…)`.

**Opérations terminales** : elles **déclenchent** le calcul :
- `iterator()`, `toList()`, `toArray()`, `count()`, `max(Comparator)` / `min` (renvoient un `Optional`), `anyMatch` / `allMatch` / `noneMatch`, `forEach`, `collect(…)`, `sum()` (sur un `IntStream`).

> ⚠️ **Un stream ne peut servir qu'une fois.** Après l'opération terminale, le réutiliser (même un stream intermédiaire) lève `IllegalStateException: stream has already been operated upon or closed`.

### 6.3 Les exercices du TD4 (vérifiés)

```java
// Pièces voisines d'une pièce p
Stream<Piece> voisines = Stream.of(Direction.values())
                               .map(d -> p.pieceSuivante(d))
                               .filter(v -> v != null);

// Méthode stream() de Piece
public Stream<ObjetZork> stream() { return lObj.stream(); }

// Compter les objets qui satisfont pred
long countPred(Piece p, Predicate<? super ObjetZork> pred) {
    return p.stream().filter(pred).count();
}

// choisirPiece avec des stream
public Piece choisirPiece(Piece p, Predicate<? super ObjetZork> pred) {
    return Stream.of(Direction.values())
                 .map(d -> p.pieceSuivante(d))
                 .filter(v -> v != null)
                 .max(Comparator.comparingLong(v -> countPred(v, pred)))
                 .orElse(null);                       // Optional vide -> null
}

// flatMap : tous les objets de toutes les pièces voisines
List<ObjetZork> tous = Stream.of(Direction.values())
    .map(d -> p.pieceSuivante(d)).filter(v -> v != null)
    .flatMap(v -> v.stream())
    .toList();

// collect(toMap(...)) : direction -> objets de la pièce voisine
Map<Direction, List<ObjetZork>> getMapDirToOz(Piece p) {
    return Stream.of(Direction.values())
                 .filter(d -> p.pieceSuivante(d) != null)
                 .collect(toMap(d -> d, d -> p.pieceSuivante(d).stream().toList()));
}
// version filtrée par pred : .stream().filter(pred).toList()
```

### 6.4 `Optional<T>`

Il évite de renvoyer `null` quand il n'y a pas de résultat (par exemple le `max` d'un stream vide). Méthodes : `isPresent()`, `isEmpty()`, `get()` (seulement si présent !), `orElse(valeurParDéfaut)`.

### 6.5 `Collectors`

Avec `import static java.util.stream.Collectors.*;` :
- `toList()`, `toSet()` ;
- `toCollection(() -> new LinkedList<>())` : on choisit la classe du résultat ;
- `toMap(keyMapper, valueMapper)`.

---

## 7. Observer (comportement)

**Problème** : plusieurs objets (les **observateurs**) doivent être **prévenus automatiquement** quand un autre objet (le **sujet**) change, sans que le sujet connaisse leurs classes concrètes.

```java
public interface Observateur { void miseAJour(String evenement); }   // interface fonctionnelle !

public class Sujet {
    private final List<Observateur> observateurs = new ArrayList<>();
    public void ajouterObservateur(Observateur o) { observateurs.add(o); }
    public void retirerObservateur(Observateur o) { observateurs.remove(o); }
    protected void notifier(String evt) { for (Observateur o : observateurs) o.miseAJour(evt); }
}

sujet.ajouterObservateur(e -> System.out.println("Log : " + e));
```

Usages typiques : l'**affichage** (View) qui observe le **modèle** (Model) en MVC, ou les écouteurs d'événements en interface graphique.

---

## 8. Héritage contre composition (Effective Java, item 18)

- L'**héritage** casse l'encapsulation : la sous-classe dépend des **détails d'implémentation** de la classe mère. Exemple classique : une sous-classe de `HashSet` qui compte les ajouts, en redéfinissant `add` **et** `addAll`, compte deux fois, car `addAll` de `HashSet` appelle `add`.
- La **composition + délégation** (un attribut du type de l'interface, auquel on transmet les appels) est plus robuste : c'est exactement ce que font **Decorator** et **Strategy**.
- On réserve l'héritage aux vraies relations « **est un** », et aux classes **conçues** pour être étendues.

---

## 9. MVC et Command (TD5)

### 9.1 MVC (Model / View / Controller)

| Couche | Rôle | Dépend de |
|---|---|---|
| **Model** | les données (Room, Gamer, ObjetZork, ZorkMap) ; **aucun affichage** | rien |
| **View** | toutes les interactions avec l'utilisateur (affichage, lecture des choix) | rien (ni Model ni Controller) |
| **Controller** | exécute les commandes : demande à la View ce que veut l'utilisateur, puis agit sur le Model | Model et View |

### 9.2 Command

**Problème** : représenter une **action** comme un **objet**, pour pouvoir la stocker dans un menu, la passer en paramètre, l'annuler, la journaliser…

```java
public interface Command { void execute(); }

public class GoCommand implements Command {
    private final Joueur joueur;
    private final Direction direction;
    public GoCommand(Joueur j, Direction d) { joueur = j; direction = d; }
    @Override public void execute() {
        Piece suivante = joueur.getPiece().pieceSuivante(direction);
        if (suivante != null) joueur.setPiece(suivante);
    }
}

Map<String, Command> commandes = new HashMap<>();
commandes.put("nord", new GoCommand(j, Direction.NORD));
commandes.get("nord").execute();      // le joueur passe dans la pièce au nord
```

Dans le TD, `RoomInventory`, `GamerInventory`, `TakeObject`, `DropObject` et `GoCommand` implémentent `Command`. Pour afficher et choisir, elles utilisent la View (`ListView<E>` avec `show()` et `readChoice()`), puis rappellent `showMenu()`.

---

## 10. Builder (création, TD6, partiel 2026)

### 10.1 Le problème

Un constructeur avec beaucoup de paramètres, dont plusieurs optionnels :
```java
new UniteEnseignement("POO2", "Design Patterns", 4, 1, 2, 1, 4);   // lequel est lequel ???
```

### 10.2 La recette

1. Une classe **builder**, dont le constructeur prend **les paramètres obligatoires**.
2. Les valeurs **par défaut** sont dans les attributs **du builder**.
3. Une méthode par paramètre optionnel, qui **renvoie `this`** (pour enchaîner les appels).
4. Une méthode **`build()`** qui crée et renvoie l'objet.
5. La classe construite a **un seul constructeur, qui prend le builder**, avec une visibilité réduite (`private` si le builder est une classe imbriquée, package-private sinon).
6. Les **vérifications** (préconditions) se font dans le builder, en levant `IllegalArgumentException` ou `NullPointerException`.

```java
UniteEnseignement poo2 = new UEBuilder("POO2", "Design Patterns")
                             .withNumSemestre(4)
                             .build();
```

**Version « classe imbriquée statique »** (celle du partiel 2026) : le constructeur de `Gamer` peut alors être **`private`**, et chaque classe accède aux champs privés de l'autre.

```java
public class Gamer {
    private final String nom; …
    private Gamer(GamerBuilder b) { this.nom = b.nom; … }
    public static GamerBuilder builder(String nom) { return new GamerBuilder(nom); }

    public static class GamerBuilder {
        private final String nom;
        private int poidsMax = 100;                    // valeurs par défaut ICI
        private GamerBuilder(String nom) { this.nom = nom; }
        public GamerBuilder poidsMax(int p) {
            if (p <= 0) throw new IllegalArgumentException();
            poidsMax = p;
            return this;
        }
        public Gamer build() { return new Gamer(this); }
    }
}
Gamer g = Gamer.builder("Zork").poidsMax(150).personnalite("Courageux").build();
```

### 10.3 Builders et héritage (TD6 ex. 2)

On crée une `AbstractListView<E>` (attributs communs : titre, en-tête, liste, pied de page) et un `AbstractListViewBuilder<E>` (méthodes communes). On en dérive `MenuView` / `MenuViewBuilder` et `GUIView` / `GUIViewBuilder`, ce dernier ajoutant le paramètre `JFrame`. Le `build()` de chaque builder concret renvoie un `ListView<E>` : le code client **ne connaît pas** la classe concrète.

---

## 11. Généricité : les jokers `? extends` et `? super`

**Règle PECS : Producer Extends, Consumer Super.**
- `Iterator<? extends E>` : on **lit** des E dans l'itérateur (il les **produit**). Un `Iterator<String>` convient pour E = Object.
- `Predicate<? super E>` : le prédicat **consomme** des E. Un `Predicate<Object>` convient pour E = String.
- `Function<? super T, ? extends R>` : elle consomme des T et produit des R.

C'est pour cela que `FilterIterator` et `MappingIterator` ont ces signatures : elles acceptent le maximum de types.

---

## 12. Exceptions et contrats (évalués au partiel)

| Situation | Exception |
|---|---|
| `next()` alors qu'il n'y a plus d'élément | `NoSuchElementException` |
| opération optionnelle non supportée (`remove`, `add` sur une vue non modifiable) | `UnsupportedOperationException` |
| paramètre `null` interdit | `NullPointerException` |
| paramètre invalide (poids ≤ 0…) | `IllegalArgumentException` |
| état invalide (stream déjà consommé…) | `IllegalStateException` |

**Contrat d'`Object`** : si `a.equals(b)`, alors `a.hashCode() == b.hashCode()`. Les tableaux ne le respectent pas (égalité par référence), d'où la classe `BetterArray<E>` du TD1, qui redéfinit les deux méthodes avec `Arrays.equals` et `Arrays.hashCode`.
