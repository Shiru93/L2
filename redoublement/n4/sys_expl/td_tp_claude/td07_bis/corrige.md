# TD7 bis : corrigé

## Ex. 1 ([ex1.c](corrige/ex1.c), chaque cas exécuté)
1. `ab|cd|e|`. Le `read` suivant renvoie 0.
2. `ab|cd|e|`, puis **blocage** : le parent garde lui-même une extrémité d'écriture ouverte, donc jamais de fin de fichier.
3. `enfant tué par signal 13` (**SIGPIPE**) : écriture dans un tube sans lecteur.
4. `ba|r\n|fo|o\n|` : `bar` sort **avant** `foo`. `printf` remplit un tampon, vidé seulement à la fin (stdout est un tube), alors que `write` est immédiat.
5. `sa|lu|t|`. Les redirections survivent à `exec`.
6. **Interblocage** : le tube ne contient que 64 Kio (Linux). L'enfant bloque dans `write`, le parent dans `wait`.

## Ex. 2 ([ex2.c](corrige/ex2.c), même résultat que le shell)
1. 2 tubes, 3 `fork`, **4** `dup2` (cut : 1 ; grep : 0 et 1 ; wc : 0).
3. Chaque enfant ferme tout ce qu'il n'utilise pas, **et** les originaux après `dup2`. Le parent ferme les quatre extrémités. Si `grep` garde ouverte l'écriture de son tube d'entrée, il attend une fin de fichier que **lui-même** empêche : blocage.

Dans le code, le parent ferme `t1[1]` avant de créer les enfants suivants : ils n'en héritent pas.

## Ex. 3 ([ex3.c](corrige/ex3.c))
1. Un tube est unidirectionnel. Avec un seul, le parent pourrait relire ses propres lignes.
2. Le **parent** dans `read`, `sort` dans `read` : `sort` n'écrit rien avant la fin de son entrée, et cette fin ne vient qu'à la fermeture de `aller[1]`.
4. `sort` : **oui**, il lit tout avant d'écrire. `cat` : **non**. Il écrit au fur et à mesure dans `retour`, que personne ne vide ; quand ce tube est plein, `cat` bloque, cesse de lire, `aller` se remplit et le parent bloque dans `write`. Il faudrait `poll`, ou un second processus pour lire.
