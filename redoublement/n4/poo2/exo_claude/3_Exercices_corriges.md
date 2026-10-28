# POO2 : exercices corrigés et expliqués (TD 1 à 6)

> **Le code a été compilé et exécuté** (javac). Pour TD5 et TD6, on a utilisé de petites classes « bouchons » (Room, Gamer, ZorkMap, ListView) qui imitent celles du TD. Les sorties indiquées sont celles obtenues.
> Seule exception : `ArrayListIterator` (TD1 ex. 2) est décrit en une phrase, sans code compilé.
> On suppose `ObjetZork(String nom, int poids, boolean estTransportable)` avec `getNom()`, `getPoids()` et `estTransportable()`.

---

## TD1 : Iterator et Enum

### Ex. 1 : `Array<E>`, avec le même contrat qu'un tableau, et itérable

```java
public class Array<E> implements Iterable<E>, Cloneable {
    public final int length;                 // comme un tableau : attribut public final
    private final E[] elts;

    @SuppressWarnings("unchecked")
    public Array(int length) {
        this.length = length;
        this.elts = (E[]) new Object[length]; // on ne peut pas faire new E[length]
    }

    public E get(int i) { return elts[i]; }   // lève ArrayIndexOutOfBoundsException, comme un tableau
    public void set(int i, E e) { elts[i] = e; }

    @Override
    public Iterator<E> iterator() { return new ArrayIterator<>(elts); }
}
// for (String s : arr) ...   ->  :x:null:z
```

> 💡 **Pourquoi `(E[]) new Object[length]` ?** À cause de l'effacement des types : Java ne connaît pas E à l'exécution, donc `new E[n]` est interdit.

### Ex. 2 : `BetterArray<E>`, qui respecte le contrat d'`Object`

```java
@Override public boolean equals(Object o) {
    if (this == o) return true;
    if (!(o instanceof BetterArray)) return false;
    BetterArray<?> other = (BetterArray<?>) o;
    return Arrays.equals(elts, other.elts);   // égalité de CONTENU
}
@Override public int hashCode() { return Arrays.hashCode(elts); }  // cohérent avec equals
```

`ArrayListIterator<E> implements ListIterator<E>` ajoute `hasPrevious()` (`index > 0`), `previous()` (`elts[--index]`), `nextIndex()` (`index`) et `previousIndex()` (`index - 1`). Les opérations `add` et `remove` lèvent `UnsupportedOperationException`, car la taille est fixe ; `set` est possible.

### Ex. 3 : `FilterNotNullIterator`
Voir le cours, section 2.4. Avec `{null, "aa", null, null, "bb", "cc", null}`, on obtient `findNext(0) = 1`, `findNext(4) = 4`, et l'affichage `:aa:bb:cc` ✓.

### Ex. 4 : `FilterTransportableIterator`
Même code, en remplaçant `tab[index] == null` par `!tab[index].estTransportable()` dans `findNext`.
→ **On remarque que seul le test change**, et c'est la motivation de Strategy (TD2).

### Ex. 5 : `ObjetZork` en enum
Voir le cours, section 3.2. On liste les objets du jeu comme constantes, avec des attributs `final` et un constructeur privé.

---

## TD2 : Strategy et lambdas

### Ex. 1 : deux prédicats
```java
public class TestNotNull<E> implements Predicate<E> {
    @Override public boolean test(E e) { return e != null; }
}
public class TestTransportable implements Predicate<ObjetZork> {
    @Override public boolean test(ObjetZork oz) { return oz.estTransportable(); }
}

Predicate<String> nn = new TestNotNull<>();
for (String s : tabStr) if (nn.test(s)) System.out.println(":" + s);
```

### Ex. 2 : `FilterArrayIterator<E>`

**Analyse** : FilterNotNullIterator et FilterTransportableIterator ont le même code (tableau, index, findNext, hasNext, next). **Seul le test diffère.** On **isole ce qui varie** dans une stratégie `Predicate<? super E>`, passée au constructeur.

```java
public class FilterArrayIterator<E> implements Iterator<E> {
    private final E[] tab;
    private final Predicate<? super E> pred;    // la stratégie
    private int index;
    public FilterArrayIterator(E[] tab, Predicate<? super E> pred) {
        this.tab = tab; this.pred = pred; this.index = findNext(0);
    }
    private int findNext(int i) {
        while (i < tab.length && !pred.test(tab[i])) i++;
        return i;
    }
    public boolean hasNext() { return index < tab.length; }
    public E next() {
        if (!hasNext()) throw new NoSuchElementException();
        E res = tab[index]; index = findNext(index + 1); return res;
    }
}
```

Poids > 10 : avec une classe `TestPoidsSup10 implements Predicate<ObjetZork>` (`return oz.getPoids() > 10;`), on obtient `new FilterArrayIterator<>(tabOz, new TestPoidsSup10())` → `:oz2:oz4:oz5` ✓.

### Ex. 3 : lambdas
1. Poids < 15 : `new FilterArrayIterator<>(tabOz, oz -> oz.getPoids() < 15)` → `:oz1:oz3:oz5:oz6` ✓
2. Les trois conditions : `oz -> oz != null && oz.estTransportable() && oz.getPoids() < 15`. **L'ordre compte** : le test `!= null` doit être fait en premier (évaluation paresseuse de `&&`).
3. Tri par longueur : `lStr.sort((s1, s2) -> s1.length() - s2.length());` → `::z:aa:bb:cc:abcd:123456` ✓ (le tri est **stable** : aa, bb et cc gardent leur ordre).

---

## TD3 : Decorator

### Ex. 1 : `FilterIterator<E>`
Voir le cours, section 5.3 (code complet). `new FilterIterator<>(lStr.iterator(), s -> s != null)` → `:aa:bb:cc` ✓.

Poids > 10 : `new FilterIterator<>(new ArrayIterator<>(tabOz), oz -> oz.getPoids() > 10)` → `:oz2:oz4:oz5` ✓.

> 💡 **Différence avec FilterArrayIterator** : FilterIterator décore **n'importe quel `Iterator`** (liste, ensemble, tableau, autre décorateur…). On n'a plus besoin d'une classe par structure de données.

### Ex. 2 : `NameFunction` (Singleton) et `MappingIterator`
```java
public class NameFunction implements Function<ObjetZork, String> {
    public static final NameFunction theInstance = new NameFunction();
    private NameFunction() { }
    @Override public String apply(ObjetZork oz) { return oz.getNom(); }
}
// NameFunction f = NameFunction.theInstance;
```
`MappingIterator` : voir le cours. `new MappingIterator<>(new ArrayIterator<>(tabOz), NameFunction.theInstance)` → `:oz1name:oz2name:…` ✓.

### Ex. 3 : combiner les décorateurs (noms qui commencent par "Pi")
```java
Iterator<String> iterStr =
    new FilterIterator<>(
        new MappingIterator<>(new ArrayIterator<>(tabOz), NameFunction.theInstance),
        s -> s.startsWith("Pi"));
// :Pizza:Pistolet
```
(Dans l'énoncé, `tabOz` ne contient pas oz6 « Pistolet » ; avec le tableau complet, on obtient bien Pizza et Pistolet.)

> L'énoncé contient une coquille : la boucle utilise `iter` au lieu de `iterStr`.

### Ex. 4 : fabriquer des ObjetZork à partir d'une liste de noms
```java
Iterator<ObjetZork> iterOz =
    new MappingIterator<>(
        new FilterIterator<>(lStr.iterator(), s -> s != null),       // 1. on enlève les null
        s -> new ObjetZork(s, randGen.nextInt(100), randGen.nextBoolean()));  // 2. on crée
```
**L'ordre compte** : on filtre **avant** de créer, sinon `new ObjetZork(null, …)`.

---

## TD4 : Stream

Tout est dans le cours, section 6.3 (code compilé). Les réponses en bref :

1. `Stream.of(Direction.values())`
2. `Stream.of(Direction.values()).map(d -> p.pieceSuivante(d)).filter(v -> v != null)`
3. `public Stream<ObjetZork> stream() { return lObj.stream(); }`
4. `return p.stream().filter(pred).count();`
5. `.max(Comparator.comparingLong(v -> countPred(v, pred))).orElse(null)`

**flatMap** :
```java
List<ObjetZork> tous = Stream.of(Direction.values())
    .map(d -> p.pieceSuivante(d)).filter(v -> v != null)
    .flatMap(v -> v.stream())
    .toList();
```

**collect / toMap** :
- **Q1 (que produit l'exemple ?)** : une `Map` qui associe à chaque **pièce voisine** la **liste des objets** qu'elle contient. Remarque : l'exemple de l'énoncé a une coquille, `p.pieceSuivante()` sans argument dans le `filter`, qu'il faut lire `p.pieceSuivante(d)`. De plus, si deux directions mènent à la même pièce, `toMap` lève `IllegalStateException` (clé dupliquée).
- **Q2** : `getMapDirToOz` : voir le cours. On met la **direction** comme clé : `toMap(d -> d, d -> p.pieceSuivante(d).stream().toList())`.
- **Q3** : la même chose, avec `.stream().filter(pred).toList()`.

**Version boucle de `choisirPiece` : attention au bug.** Avec `int max = 0;` et `if (count > max)`, la méthode renvoie `null` si aucune voisine n'a d'objet qui satisfait le prédicat, alors qu'il y a des voisines. Pour respecter la spécification, on initialise **`max = -1`**.

---

## TD5 : MVC et Command

Les 4 commandes implémentent `Command { void execute(); }`. Elles utilisent la **View** (`ListView<E>` : `show()` et `readChoice()`) et le **Model** (Room, Gamer, ZorkMap), mais **n'affichent rien elles-mêmes**.

```java
public class RoomInventory implements Command {
    private final Gamer gamer;
    public RoomInventory(Gamer gamer) { this.gamer = gamer; }
    @Override public void execute() {
        ListView<ObjetZork> view = buildMenu(gamer.getLocation());   // Room est Iterable
        view.show();
        Game.showMenu();
    }
}
// GamerInventory : identique, avec buildMenu(gamer)  (Gamer est Iterable)

public class TakeObject implements Command {
    private final Gamer gamer;
    public TakeObject(Gamer gamer) { this.gamer = gamer; }
    @Override public void execute() {
        Room room = gamer.getLocation();
        ListView<ObjetZork> view = buildMenu(room);
        view.show();
        ObjetZork choix = view.readChoice();
        if (choix != null && room.remove(choix)) gamer.take(choix);
        Game.showMenu();
    }
}
// DropObject : symétrique (buildMenu(gamer), gamer.drop(choix), room.add(choix))

public class GoCommand implements Command {
    private final Gamer gamer;
    private final ZorkMap map;
    public GoCommand(Gamer gamer, ZorkMap map) { this.gamer = gamer; this.map = map; }
    @Override public void execute() {
        EnumMap<Direction, Room> sorties = map.nextValidLocation(gamer.getLocation());
        ListView<Direction> view = buildMenu(sorties.keySet());       // Set est Iterable
        view.show();
        Direction d = view.readChoice();
        if (d != null) gamer.setLocation(sorties.get(d));
        Game.showMenu();
    }
}
```

**Ex. 4 : `showMenu()`** : on affiche la liste des commandes possibles (une `ListView<Command>`, ou une `Map<String, Command>`), on lit le choix, puis on appelle `execute()`. On s'arrête si le joueur possède l'objet TRESOR : on teste par exemple `for (ObjetZork o : gamer) if (o == ObjetZork.TRESOR) …`, où `==` suffit grâce à l'enum.

---

## TD6 : Builder

### Ex. 1 : `ListeViewBuilder<E>` (compilé et testé)
```java
public class ListeViewBuilder<E> {
    String title = " ";
    String header = " ";
    List<E> list;                          // obligatoire
    String footer = " ";

    public ListeViewBuilder(Iterable<E> items) {
        if (items == null) throw new NullPointerException();
        list = new ArrayList<>();
        for (E e : items) list.add(e);
    }
    public ListeViewBuilder<E> withTitle(String t)  { title = t;  return this; }
    public ListeViewBuilder<E> withHeader(String h) { header = h; return this; }
    public ListeViewBuilder<E> withFooter(String f) { footer = f; return this; }
    public ListView<E> build() { return new MenuView<>(this); }   // le client ne voit que ListView
}

class MenuView<E> implements ListView<E> {
    private final String title, header, footer;
    private final List<E> list;
    MenuView(ListeViewBuilder<E> b) {            // package-private
        title = b.title; header = b.header; list = new ArrayList<>(b.list); footer = b.footer;
    }
    …
}

ListView<ObjetZork> v = new ListeViewBuilder<>(room).withTitle("Objets").build();
```

### Ex. 2 : hiérarchie de builders
- `AbstractListView<E> implements ListView<E>` : attributs communs (title, header, list, footer) et un constructeur `protected AbstractListView(AbstractListViewBuilder<E> b)`.
- `AbstractListViewBuilder<E>` : attributs communs avec leurs valeurs par défaut, méthodes `withTitle`… et `public abstract ListView<E> build();`.
- `MenuViewBuilder<E> extends AbstractListViewBuilder<E>` : `build()` renvoie `new MenuView<>(this)`.
- `GUIViewBuilder<E>` : il ajoute un paramètre **obligatoire** `JFrame frame` dans son constructeur, et `build()` renvoie `new GUIView<>(this)`.

> ⚠️ **Petit piège** : `withTitle` défini dans la classe abstraite renvoie un `AbstractListViewBuilder<E>`, et l'on « perd » le type concret dans le chaînage. Ce n'est pas grave ici, puisque `build()` est déclarée dans la classe abstraite. La solution « pro » (Effective Java, item 2) utilise un type générique récursif `B extends AbstractListViewBuilder<E, B>` et une méthode `self()`. C'est hors programme, mais bon à savoir.

---

## Partiel de mai 2026
Le corrigé détaillé se trouve dans `n4/poo2/partiels/p2/2025-2026/corrige_partiel_poo2_mai2026.md` (UnmodifiableCollection/Iterator + Builder de Gamer). Le code de `UnmodifiableCollection` et du Builder de `Gamer` a été **recompilé et testé** : `add` est refusé, `iterator().remove()` est refusé, et les validations du builder lèvent bien `IllegalArgumentException`.
