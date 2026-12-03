# TP5 bis : corrigé

Les programmes corrigés passent ThreadSanitizer sans avertissement.

1. [journal.c](corrige/journal.c). Problèmes : dépêche affichée plusieurs fois, dépêche sautée, lettres mélangées, et plantage possible (`prochaine` dépasse le NULL final). **Lire, tester et avancer** l'indice forment une seule section critique. Avec deux mutex, un rédacteur peut choisir sa dépêche pendant qu'un autre affiche.
2. [course.c](corrige/course.c). Le sémaphore finit à **1** : au tour suivant, la porte serait déjà ouverte.
3. [tapis.c](corrige/tapis.c), 50 exécutions à 3000. Une usine et un emballeur ne touchent jamais la même case en même temps : les sémaphores l'empêchent. En inversant `wait` et `lock` avec un verrou par extrémité, on ne bloque pas forcément, mais on tient un verrou en dormant ; avec un **seul** mutex partagé, c'est l'interblocage. Avec un seul FIN, un emballeur attend pour toujours, et `main` aussi.
4. [triangle.c](corrige/triangle.c), identique à la version séquentielle 50 fois. Sans second portillon, un thread rapide peut finir le tour suivant et consommer un jeton `entree` destiné à un thread encore endormi : les étapes se mélangent.
5. [eau.c](corrige/eau.c). L'O attend aussi que ses deux H aient fini de s'afficher (`h_lie`) avant de rendre le mutex.
