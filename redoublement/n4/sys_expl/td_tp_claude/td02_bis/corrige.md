# TD2 bis : corrigé

Code : [ex1.c](corrige/ex1.c), [double.c](corrige/double.c), [ex3.c](corrige/ex3.c), [ex4.c](corrige/ex4.c).

## Ex. 1
1. `argv` = `"./ex1" "un" "deux" "trois" NULL` ; `v` = `"titi" "trois" "un" NULL "toto" NULL`.
2. L'ordre est fixé par `wait` (vérifié) :
```
debut
./ex1 un
trois un
```
3. `titi` est `argv[0]` de echo, qui n'affiche qu'à partir de `argv[1]`. `toto` est **après** le premier NULL : le tableau s'arrête là.
4. Non, l'enfant modifie **sa copie** de la mémoire.
5. `execv` ne cherche pas dans le PATH : les deux échouent. On voit `debut`, `rate`, `fin`.

## Ex. 2 (vérifié pour k = 3 : 8 feuilles)
1. **4** processus. Le `fork` crée un processus, puis parent **et** enfant deviennent `double 1` ; l'`exec` ne crée rien, il garde le PID.
2. u(0) = 1, u(k) = 2·u(k−1), donc **u(k) = 2ᵏ**.
3. **2ᵏ** `feuille` et **0** `jamais`, si tous les `exec` réussissent.
4. `k=2 ` n'a pas de `\n` : il reste dans le tampon, qui est en mémoire… et `exec` **remplace la mémoire**. Il n'est jamais écrit. Sans tampon, chaque processus écrirait avant son `fork` : 1 + 2 + … + 2ᵏ⁻¹ = **2ᵏ − 1** (3 pour k = 2, vérifié).
5. Personne ne fait `wait`. Le shell n'attend que le processus initial ; les autres deviennent orphelins.

## Ex. 3 (vérifié)
1. sorti avec 0.
2. sorti avec **44** : un statut tient sur 8 bits, 300 − 256 = 44.
3. sorti avec **1** : c'est `false` qui se termine, `exit(9)` n'est jamais atteint.
4. sorti avec **9** : `exec` a échoué, on continue.
5. signal **9**.

## Ex. 4
1. La boucle part de **0** : elle traite le nom du programme. Il faut `i = 1`.
2. `execlp` : il manque **arg0** (`"wc"`).
3. Il manque le **NULL** final.
4. Pas de `exit` après l'échec d'`execlp` : l'enfant continue la boucle et fait des `fork`.
5. `wait` **dans** la boucle : les `wc` s'exécutent l'un après l'autre. Il faut `while (wait(NULL) != -1);` après la boucle.

Version corrigée : [ex4.c](corrige/ex4.c).
