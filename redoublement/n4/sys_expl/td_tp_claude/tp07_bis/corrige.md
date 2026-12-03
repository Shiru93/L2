# TP7 bis : corrigé

1. [majuscules.c](corrige/majuscules.c). 9 `close` : 2 chez l'enfant 1, 3 chez l'enfant 2, 4 chez le parent. Si l'enfant 2 garde `t1[1]`, l'enfant 1 ne voit jamais la fin de `t1`, donc ne meurt pas, donc `t2` reste ouvert, donc l'enfant 2 ne se termine pas non plus : **interblocage**.
2. [redirige.c](corrige/redirige.c). Pas de `fork`. Le message part sur **2**, qui n'est pas redirigé.
3. [relie.c](corrige/relie.c), même résultat que le shell.
4. [calculette.c](corrige/calculette.c). Un `read` plus gros pourrait prendre une demi-ligne ou deux lignes. Sans `'\n'`, l'enfant attendrait la suite, et le parent attendrait la réponse : il faut l'ajouter.
5. Type **p**. `cat` se termine quand **tous** les écrivains ont fermé : `echo` ferme tout de suite. Avec `exec 3>boite`, le shell garde une extrémité ouverte entre les deux `echo`.
