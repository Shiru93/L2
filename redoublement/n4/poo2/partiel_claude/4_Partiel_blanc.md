# POO2 : partiel blanc (2 h, sur papier)

> Contexte Zork. On dispose de :
> - `ObjetZork(String nom, int poids, boolean estTransportable)`, avec `getNom()`, `getPoids()` et `estTransportable()` ;
> - `enum Direction { NORD, SUD, EST, OUEST }` ;
> - `Piece implements Iterable<ObjetZork>`, avec `Piece pieceSuivante(Direction d)` (renvoie `null` s'il n'y a pas de pièce dans cette direction) et `Stream<ObjetZork> stream()`.
>
> Compétences évaluées : appliquer correctement un design pattern, et utiliser correctement les exceptions pour les violations de préconditions.

---

## Exercice 1 : Iterator et Decorator (6 pts)

1. (3 pts) Écrire une classe générique `LimitIterator<E>` qui **décore** un itérateur pour ne renvoyer **que ses n premiers éléments** au plus. Le constructeur prend un `Iterator<? extends E>` et un entier n. Il lève `NullPointerException` si l'itérateur est `null`, et `IllegalArgumentException` si n < 0. `next()` respecte le contrat d'`Iterator`.
2. (1 pt) Avec `LimitIterator`, `FilterIterator` et `MappingIterator`, écrire une expression qui donne un itérateur sur les **noms** des **3 premiers** objets **transportables** d'une pièce p.
3. (2 pts) Un étudiant veut compter les ajouts dans un `HashSet`. Il écrit une sous-classe `InstrumentedHashSet<E> extends HashSet<E>`, qui redéfinit `add` (`nbAjouts++`) et `addAll` (`nbAjouts += c.size()`), puis appelle `addAll(List.of("a", "b", "c"))`. Que vaut `nbAjouts` ? Pourquoi ? Quel principe proposez-vous à la place ? Esquisser la solution.

## Exercice 2 : Strategy et Singleton (5 pts)

```java
public interface StrategieDeplacement {
    Piece choisirPiece(Piece p, Predicate<? super ObjetZork> pred);
}
```

1. (3 pts) Écrire une classe `StrategieMoinsLourde`, qui applique le **Singleton**. Sa méthode `choisirPiece` renvoie, parmi les pièces voisines de p, celle dont le **poids total des objets satisfaisant pred** est **minimal**, ou `null` s'il n'y a aucune voisine. Utiliser des **boucles**.
2. (2 pts) Réécrire `choisirPiece` avec des **Stream**.

## Exercice 3 : Stream (4 pts)

`List<ObjetZork> lOz` est donnée. Écrire une expression (un seul enchaînement d'appels) pour :
1. la liste des **noms** des objets transportables, **triés par poids croissant** ;
2. le **poids total** de tous les objets ;
3. un booléen qui dit si **au moins un** objet pèse plus de 40 ;
4. le **nom** de l'objet non transportable le **plus léger**, ou `"aucun"` s'il n'y en a pas.

## Exercice 4 : Builder (4 pts)

On veut créer des `ObjetZork` avec :
- un **nom obligatoire** ;
- un poids (par défaut 1, **strictement positif**) ;
- un caractère transportable (par défaut `true`) ;
- une description (par défaut `""`, jamais `null`).

1. (3 pts) Écrire la classe (appelée ici `ObjetZorkB`) et son builder, en **classe imbriquée statique**, avec une méthode `static Builder builder(String nom)`.
2. (1 pt) Écrire l'instruction qui crée une statue non transportable de poids 300, avec la description « en marbre ».

## Exercice 5 : Questions de cours (1 pt chacune, bonus)

1. Donner la catégorie de : Iterator, Builder, Decorator, Strategy, Singleton.
2. Qu'est-ce qu'une *functional interface* ? Citer trois exemples avec leur méthode.
3. Dans le MVC, quelle couche n'a **le droit de rien afficher** ? Laquelle déclenche les interactions ?
4. Pourquoi un `Stream` ne peut-il pas être réutilisé ? Que se passe-t-il si on essaie ?

---
---

# CORRIGÉ (code compilé et exécuté)

## Ex. 1

**1.**
```java
public class LimitIterator<E> implements Iterator<E> {
    private final Iterator<? extends E> it;
    private int restants;

    public LimitIterator(Iterator<? extends E> it, int n) {
        if (it == null) throw new NullPointerException();
        if (n < 0) throw new IllegalArgumentException("n < 0");
        this.it = it;
        this.restants = n;
    }

    @Override public boolean hasNext() { return restants > 0 && it.hasNext(); }

    @Override public E next() {
        if (!hasNext()) throw new NoSuchElementException();
        restants--;
        return it.next();
    }
}
// [1,2,3,4,5] limité à 3  ->  :1:2:3
```

**2.**
```java
Iterator<String> it =
    new MappingIterator<>(
        new LimitIterator<>(
            new FilterIterator<>(p.iterator(), oz -> oz.estTransportable()), 3),
        oz -> oz.getNom());
```
On **filtre avant de limiter** (sinon on prendrait les 3 premiers objets, transportables ou non).

**3.** `nbAjouts` vaut **6**, et non 3 (vérifié). `HashSet.addAll` appelle `add` pour chaque élément, donc chaque élément est compté deux fois : une fois dans `addAll`, une fois dans `add`. La sous-classe dépend d'un **détail d'implémentation** de la classe mère : **l'héritage casse l'encapsulation**.

**Solution** : la **composition** (Effective Java, item 18). On garde un attribut `Collection<E>` et on **délègue** :
```java
public class CountingCollection<E> extends AbstractCollection<E> {
    private final Collection<E> c;          // composition
    private int nbAjouts = 0;
    public CountingCollection(Collection<E> c) { this.c = c; }
    @Override public boolean add(E e) { nbAjouts++; return c.add(e); }
    @Override public Iterator<E> iterator() { return c.iterator(); }
    @Override public int size() { return c.size(); }
}
// addAll(3 éléments)  ->  nbAjouts = 3
```
C'est exactement la structure d'un **Decorator**.

## Ex. 2

**1.**
```java
public class StrategieMoinsLourde implements StrategieDeplacement {
    public static final StrategieMoinsLourde INSTANCE = new StrategieMoinsLourde();
    private StrategieMoinsLourde() { }

    private static int poidsTotal(Piece p, Predicate<? super ObjetZork> pred) {
        int total = 0;
        for (ObjetZork oz : p) if (pred.test(oz)) total += oz.getPoids();
        return total;
    }

    @Override
    public Piece choisirPiece(Piece p, Predicate<? super ObjetZork> pred) {
        Piece res = null;
        int min = Integer.MAX_VALUE;          // ainsi la 1ère voisine est toujours retenue
        for (Direction d : Direction.values()) {
            Piece v = p.pieceSuivante(d);
            if (v != null) {
                int poids = poidsTotal(v, pred);
                if (poids < min) { min = poids; res = v; }
            }
        }
        return res;
    }
}
```

**2.**
```java
return Stream.of(Direction.values())
             .map(d -> p.pieceSuivante(d))
             .filter(v -> v != null)
             .min(Comparator.comparingInt(v -> v.stream().filter(pred)
                                                .mapToInt(ObjetZork::getPoids).sum()))
             .orElse(null);
```

## Ex. 3 (résultats obtenus avec oz1(5,T), oz2(45,T), oz3(7,F), oz4(15,F), oz5(11,T))

```java
// 1.  -> [oz1, oz5, oz2]
lOz.stream().filter(ObjetZork::estTransportable)
    .sorted(Comparator.comparingInt(ObjetZork::getPoids))
    .map(ObjetZork::getNom).toList();

// 2.  -> 83
lOz.stream().mapToInt(ObjetZork::getPoids).sum();

// 3.  -> true
lOz.stream().anyMatch(oz -> oz.getPoids() > 40);

// 4.  -> "oz3"
lOz.stream().filter(oz -> !oz.estTransportable())
    .min(Comparator.comparingInt(ObjetZork::getPoids))
    .map(ObjetZork::getNom)
    .orElse("aucun");
```

## Ex. 4

**1.**
```java
public class ObjetZorkB {
    private final String nom;
    private final int poids;
    private final boolean transportable;
    private final String description;

    private ObjetZorkB(Builder b) {                  // private : on passe obligatoirement par le builder
        nom = b.nom; poids = b.poids; transportable = b.transportable; description = b.description;
    }

    public static Builder builder(String nom) { return new Builder(nom); }

    public static class Builder {
        private final String nom;
        private int poids = 1;                       // valeurs par défaut DANS le builder
        private boolean transportable = true;
        private String description = "";

        private Builder(String nom) {
            if (nom == null) throw new NullPointerException("nom");
            this.nom = nom;
        }
        public Builder poids(int p) {
            if (p <= 0) throw new IllegalArgumentException("poids <= 0");
            poids = p;
            return this;
        }
        public Builder fixe() { transportable = false; return this; }
        public Builder description(String d) {
            if (d == null) throw new NullPointerException("description");
            description = d;
            return this;
        }
        public ObjetZorkB build() { return new ObjetZorkB(this); }
    }
}
```

**2.**
```java
ObjetZorkB statue = ObjetZorkB.builder("Statue").poids(300).fixe().description("en marbre").build();
```

## Ex. 5

1. Iterator : **comportement** ; Builder : **création** ; Decorator : **structurel** ; Strategy : **comportement** ; Singleton : **création**.
2. Une interface qui a **une seule méthode abstraite** (en dehors des méthodes d'Object). On peut donc l'implémenter avec une lambda. Exemples : `Predicate<T>.test`, `Function<T,R>.apply`, `Comparator<T>.compare`, `Supplier<T>.get`.
3. Le **Model** n'affiche rien, et le Controller non plus. C'est le **Controller** qui déclenche les interactions, en appelant la **View**.
4. Les opérations intermédiaires sont paresseuses, et l'opération terminale **consomme** la source. Réutiliser le stream lève `IllegalStateException` (« stream has already been operated upon or closed »).
