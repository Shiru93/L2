# TP2 bis : fork, wait et exec

> Miroir du **TP2** · résumé §3 · sur machine · 2 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 2](../cours/cours02.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : si_ok
`./si_ok cmd1 [args] -- cmd2 [args]` équivaut à `cmd1 args && cmd2 args`.
- Cherche `--` dans `argv` et coupe le tableau en deux, **sans** copier.
- `cmd2` ne s'exécute que si `cmd1` s'est terminée normalement avec le statut 0.
- Le statut final est celui de la dernière commande exécutée (128 + signal si elle a été tuée).
- Un seul `fork` suffit. Pourquoi ?

## Exercice 2 : repete
`./repete n cmd [args]` exécute la commande jusqu'à ce qu'elle réussisse, **n fois au plus**. Affiche sur la sortie d'erreur à quel essai elle a réussi.
```
$ ./repete 2 ls /zz ; echo $?
ls: impossible d'accéder à '/zz': Aucun fichier ou dossier de ce type
ls: impossible d'accéder à '/zz': Aucun fichier ou dossier de ce type
échec après 2 essais
2
```

## Exercice 3 : lot
`./lot K fichier` : le fichier contient une commande par ligne. Exécute-les toutes, avec **au plus K en même temps**, puis affiche le nombre d'échecs.

Pour tester : un fichier avec deux lignes `sleep 1`, une ligne vide, `false` et `echo ok` doit prendre 1 seconde avec K = 2, et signaler 1 échec.

Pourquoi `_exit` plutôt que `exit` dans l'enfant quand `exec` échoue ?

## Exercice 4 : coquille
Un minishell **différent** de celui du TP2 :
- l'invite affiche le statut précédent : `[0]> ` ;
- plusieurs commandes par ligne, séparées par `;` ;
- `cd [REP]` et `exit [n]` sont internes ;
- une commande introuvable donne le statut 127.

1. Pourquoi `cd` ne peut-il pas être exécuté par un enfant ?
2. Pourquoi faut-il `strtok_r`, et pas `strtok`, pour découper deux fois ?
3. (Bonus) Ajoute `!!`, qui relance la ligne précédente.
