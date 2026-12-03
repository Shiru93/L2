# TP7 bis : tubes et redirections

> Miroir du **TP7** · résumé §7 · sur machine · 2 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 7](../cours/cours07.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : chaîne
Le parent lit l'entrée standard et l'envoie dans un tube. L'enfant 1 met en majuscules et écrit dans un second tube. L'enfant 2 numérote les lignes et écrit sur la sortie standard.
```
$ printf 'un\ndeux\n' | ./majuscules
1: UN
2: DEUX
```
1. Combien de `close` en tout, hors fin des processus ?
2. Retire **un** `close` de `t1[1]` chez l'enfant 2. Le programme se termine-t-il ? Explique.

## Exercice 2 : redirige
`./redirige entree sortie cmd [args]` équivaut à `cmd args <entree >sortie`. Faut-il un `fork` ? Sur quel descripteur part le message si `exec` échoue ?

## Exercice 3 : relie
`./relie cmd1 a -- cmd2 b -- cmd3` équivaut à `cmd1 a | cmd2 b | cmd3`, pour un nombre **quelconque** de commandes. Le statut final est celui de la dernière.

<details><summary>Piste</summary>

Garde dans une variable `entree` le descripteur où la **prochaine** commande doit lire (0 au départ). À chaque tour : un nouveau tube (sauf le dernier), un `fork`, puis le parent ferme ce qui ne lui sert plus.
</details>

```bash
./relie ls / -- grep u -- wc -l
./relie true -- false; echo $?
```

## Exercice 4 : calculette
Le parent lit des lignes `a op b`, les envoie à un enfant par un premier tube, et affiche la réponse reçue par un second. L'enfant gère `+ - * /` et répond `erreur : ...` sinon.
```
$ printf '3 + 4\n7 / 0\nzut\n' | ./calculette
= 7
= erreur : opération
= erreur : syntaxe
```
1. Pourquoi lire les réponses **octet par octet**, jusqu'à `'\n'` ?
2. Que se passe-t-il si la dernière ligne saisie n'a pas de `'\n'` ?

## Exercice 5 : tube nommé (shell)
1. `mkfifo boite`, puis `ls -l boite`. Quel type ?
2. Dans un terminal, `cat boite`. Dans un autre, `echo salut >boite`. Pourquoi le premier `cat` se termine-t-il ?
3. Terminal 1 : `cat boite`. Terminal 2 : `exec 3>boite`, puis `echo a >&3`, `echo b >&3`, et enfin `exec 3>&-`. Explique la différence avec la question 2.
4. `rm boite`.
