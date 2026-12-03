# TP5 bis : synchronisation

> Miroir du **TP5** · résumé §5 · sur machine · 3 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 5](../cours/cours05.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## 1. À savoir traiter

### Exercice 1 : journal
[journal.c](squelettes/journal.c) : 3 rédacteurs se partagent 6 dépêches. Chaque dépêche doit être affichée **une seule fois**, sans mélange de lettres. L'ordre est libre.

1. Exécute plusieurs fois : liste **trois** problèmes différents (dont un plantage possible).
2. Corrige avec deux mutex. Quelles instructions doivent être dans la **même** section critique ?
3. Pourquoi deux mutex plutôt qu'un ?

### Exercice 2 : départ de course
Dans [course.c](squelettes/course.c), tous les « est en place » doivent précéder tous les « s'élance ». Compteur, mutex, sémaphore, et la technique de la porte qu'on se tient.

Que devient le sémaphore à la fin ? Pourquoi cette barrière n'est-elle pas réutilisable ?

### Exercice 3 : tapis roulant
Termine [tapis.c](squelettes/tapis.c) : 3 usines, 2 emballeurs, un tapis circulaire de 4 cases. Le total affiché doit être **exactement 3000**, et le programme doit se terminer.

1. Deux sémaphores et **deux** mutex (un par extrémité). Pourquoi n'est-il pas nécessaire d'en avoir un seul ?
2. Inverse `sem_wait` et `lock` dans `deposer`, puis dans les deux fonctions. Que se passe-t-il ?
3. N'envoie qu'un seul FIN. Que se passe-t-il ?

## 2. Plus difficile

### Exercice 4 : triangle
[triangle.c](squelettes/triangle.c) dessine un automate, avec deux écrans échangés à chaque étape. Répartis le calcul entre 4 threads, créés **une seule fois**. À chaque étape, tous se donnent rendez-vous ; le dernier arrivé échange les écrans et affiche.

1. Écris une barrière réutilisable à deux portillons.
2. Compare avec la version séquentielle, 50 fois :
```bash
./seq > ref; for i in $(seq 50); do ./triangle | cmp - ref; done
```
3. Enlève le second portillon et décris ce qui peut arriver.

### Exercice 5 : molécules d'eau (difficile)
[eau.c](squelettes/eau.c) : 10 atomes d'hydrogène et 5 d'oxygène arrivent dans n'importe quel ordre. Une molécule = 2 H + 1 O. On veut que l'affichage soit **toujours** deux « se lie » puis un « forme une molécule », et ainsi de suite.

<details><summary>Piste 1</summary>

Un H annonce son arrivée, puis attend d'être accepté. Un O attend deux arrivées, puis accepte deux H.
</details>
<details><summary>Piste 2</summary>

Si deux O attendent chacun deux H et en prennent un chacun, il y a un problème. Un seul O doit assembler à la fois.
</details>
<details><summary>Piste 3</summary>

Trois sémaphores à 0 (`h_dispo`, `h_accepte`, `h_lie`) et un mutex entre oxygènes.
</details>
