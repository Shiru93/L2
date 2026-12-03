# TP6 bis : entrées-sorties bas niveau

> Miroir du **TP6** · résumé §6 · sur machine · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 6](../cours/cours06.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


`open`, `read`, `write`, `close` uniquement (`printf` est permis pour les résultats de l'exercice 2).

## Exercice 1 : mon_tee
`./mon_tee [-a] fichier` recopie son entrée standard sur sa sortie standard **et** dans le fichier. Avec `-a`, on ajoute à la fin ; sinon, on écrase. Gère les `write` partiels.

1. Crée un fichier avec `umask 077`, puis avec `umask 022` : compare les permissions.
2. Dans quel cas `write` sur le fichier peut-il échouer alors que `open` a réussi ?

## Exercice 2 : mon_wc
`./mon_wc [fichier...]` affiche lignes, mots, octets, nom. Sans argument : l'entrée standard.

1. Lis par blocs de 4096. **Piège** : un mot peut être coupé entre deux `read`. Teste avec un tampon de **3** octets.
2. Un fichier introuvable n'empêche pas de traiter les suivants, mais le statut final est 1.
3. Compare avec `wc` sur `/usr/include/stdio.h`.

## Exercice 3 : copie_sure
`./copie_sure src dst` copie, mais **refuse** si `dst` existe déjà. La copie n'est lisible que par son propriétaire.

1. Quelles options d'`open` ? Pourquoi ne pas tester l'existence avant, avec `stat` ?
2. Dans quel ordre ouvrir les deux fichiers ?

## Exercice 4 : mon_cmp
`./mon_cmp f1 f2` affiche la position (à partir de 1) du premier octet différent, ou le nom du fichier qui se termine en premier, ou rien. Statuts : 0 identiques, 1 différents, 2 erreur.

Pourquoi faut-il `exact_read` et pas un simple `read`, si l'un des fichiers est un tube ? Teste avec :
```bash
(printf 'ab'; sleep 1; printf 'c') | ./mon_cmp /dev/stdin fichier_abc
```
