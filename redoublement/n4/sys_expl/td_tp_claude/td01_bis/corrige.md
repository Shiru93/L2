# TD1 bis : corrigé

Code : [ex2.c](corrige/ex2.c), [ex3.c](corrige/ex3.c), [ex4.c](corrige/ex4.c), [ex5.c](corrige/ex5.c).

## Ex. 1
1. 2 + 1 + 3 + 2 + 1 + 1 = **10**.
2. G → B → S ; E → T → S ; O → S.
3. **6**, imposé par E → T → S (3 + 2 + 1), le *chemin critique*.
4. **2** : la première fait E, T, S ; la deuxième G, B, O (4 unités, finies avant t = 5).
5. **Rien** : G n'est pas sur le chemin critique.

## Ex. 2
1. Avant le dernier `fork` :

| Processus | a | b | affiche |
|---|---|---|---|
| P | PID de E1 | PID de E2 | Y |
| E1 | 0 | **1** (jamais modifié) | X |
| E2 | PID de E1 (**copié**) | 0 | X |

Chacun crée ensuite un enfant. P a donc 3 enfants ; E1 et E2 en ont 1 chacun.

2. **6 processus**, 2 X, 1 Y, 6 Z (vérifié).
3. Oui : E1 peut aller jusqu'à son Z avant que P affiche Y. Non : après un X, le même processus affiche encore Z.

## Ex. 3 (vérifié pour n = 1 à 4)

| Cas | Forme | Nombre de `fin` |
|---|---|---|
| (a) | chaîne : chaque parent s'arrête, seul l'enfant continue | **n + 1** |
| (b) | parent et enfant continuent tous les deux | **2ⁿ** |
| (c) | étoile : P a n enfants | **n + 1** |

L'ordre est fixé dans **(a)** : le dernier enfant affiche en premier, puis son parent, jusqu'à P.

Il est fixé aussi dans **(b)** : le parent attend la mort de son enfant, donc tout le sous-arbre de celui-ci, avant d'avancer. Un seul processus progresse à la fois, et le premier `fin` est celui du processus créé à i = n − 1 le plus profond.

Dans **(c)**, rien n'impose d'ordre : P affiche `fin` avant ses `wait`.

## Ex. 4
1. `AB` **deux fois**. Le A, sans `\n`, est encore dans le tampon au premier `fork` : il est copié. Le `\n` vide ensuite le tampon, donc le deuxième `fork` ne copie rien.
2. **4 lignes** `AB` : vers un fichier, le tampon n'est vidé qu'à la fin, donc le deuxième `fork` copie aussi `AB\n`.
3. `fflush(stdout);` avant **chaque** `fork`. Avec un seul, avant le premier `fork`, il n'y a déjà plus qu'un A. Dans le fichier on a alors `AB` puis 3 lignes `B`, à cause du deuxième `fork`.

## Ex. 5
Voir [ex5.c](corrige/ex5.c). Deux `wait` font tout le travail : A attend C avant d'afficher, et P attend A **avant de créer** B. Le `exit` de chaque enfant est indispensable, sinon il continue dans le code de P.
