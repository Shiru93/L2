# TP6 bis : corrigé

1. [mon_tee.c](corrige/mon_tee.c). Avec 0666 : `rw-------` (umask 077) et `rw-r--r--` (umask 022). `write` peut échouer : disque plein, quota (`/dev/full` pour essayer).
2. [mon_wc.c](corrige/mon_wc.c). `dans_mot` est déclaré **hors** de la boucle de `read`. Mêmes nombres que `wc` sur `stdio.h`.
3. [copie_sure.c](corrige/copie_sure.c). `O_WRONLY | O_CREAT | O_EXCL`, permissions `0600`. Avec `stat` puis `open`, un autre processus peut créer le fichier **entre les deux** (situation de compétition) ; `O_EXCL` fait le test et la création d'un coup. On ouvre la source d'abord, pour ne rien créer si elle manque.
4. [mon_cmp.c](corrige/mon_cmp.c). `read` sur un tube renvoie ce qui est disponible : les deux blocs n'auraient pas la même taille alors que les contenus sont identiques.
