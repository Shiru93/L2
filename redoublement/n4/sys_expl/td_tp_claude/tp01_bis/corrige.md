# TP1 bis : corrigé

1. [petit_dejeuner.c](corrige/petit_dejeuner.c), **6,0 s** mesurées. Un seul `fork` : le parent fait eau, thé et service, l'enfant fait pain, beurre et orange (4 s). Les processus **dorment**, ils ne calculent pas. Sans `setvbuf`, la sortie vers un tube est *fully buffered* : chaque processus écrit tout d'un coup à sa mort. Comme rien n'est dans le tampon au moment des `fork`, il n'y a pas de doublon, mais l'ordre affiché ne reflète plus la réalité.
2. [appel.c](corrige/appel.c). Dates : enfants 0 et 1 à t = 3, enfants 2 et 3 à t = 4, somme 10. L'enfant 1 est **zombie** de t = 1 à t = 3 (état `Z`, `<defunct>`) : le noyau garde son statut. Avec `wait`, on les aurait dans l'ordre des **morts** : 1, 3, 0, 2.
3. [premiers.c](corrige/premiers.c). Un statut va de 0 à 255. De 1 à 10 000, il y a 1229 premiers : le résultat serait tronqué modulo 256. Si un enfant est tué, `WEXITSTATUS` n'a pas de sens : il faut tester `WIFEXITED` et signaler l'erreur.
4. [poids.c](corrige/poids.c). Il faut `lstat` (et pas `stat`), et ignorer `.` et `..`, sinon la récursion est infinie.
