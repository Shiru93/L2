# TP2 bis : corrigé

1. [si_ok.c](corrige/si_ok.c). On écrit `NULL` à la place de `--` : on a deux tableaux valides pour `execvp`. Après `cmd1`, le parent n'a plus rien à faire : il **devient** `cmd2`.
2. [repete.c](corrige/repete.c).
3. [lot.c](corrige/lot.c), **1,0 s** mesurée. Avant chaque `fork`, si K commandes tournent, on attend **une** mort. `exit` viderait et repositionnerait les `FILE *` hérités : il peut déplacer la position de lecture, partagée avec le parent, et lui faire relire des lignes. `_exit` n'y touche pas.
4. [coquille.c](corrige/coquille.c). Le répertoire courant appartient au processus : un enfant ne changerait que le sien. `strtok` garde **un seul** état interne, que le découpage en mots écraserait. Pour le bonus, garde une copie de la ligne **avant** le découpage.
