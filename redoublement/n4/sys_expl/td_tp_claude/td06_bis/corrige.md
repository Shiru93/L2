# TD6 bis : corrigé

Tout le code : [lecture.c](corrige/lecture.c).

## Ex. 1
1. `unsigned char c; return read(fd, &c, 1) == 1 ? c : EOF;`. Avec un `char` signé, 0xFF vaut −1 : on le confondrait avec **EOF**.
2. Il faut continuer à lire le mot après `size - 1` caractères, sans stocker. `abcdefg` avec `size` = 5 donne `abcd` et renvoie 4.
3. On compte les **passages** blanc → non-blanc, avec un booléen `dans_mot`.
4. Le `a` est **perdu** : il a été lu pour savoir que l'entier était fini. Il faudrait un `ungetc`, donc un tampon.
5. `fort << 8 | faible` ne dépend pas de la machine. `read(fd, n, 2)` range les octets dans l'ordre du fichier : c'est faux sur une machine petit-boutiste.

## Ex. 2
3. **4** `write` (vu avec strace) : `bonjour·`, `tout le·`, `monde\n`, `fin`.
4. **4** aussi ici : 25 octets par paquets de 8, soit 8 + 8 + 8 + 1 : `bonjour·`, `tout le·`, `monde\nfi`, `n`.
5. `fin` : il n'est encore que dans la mémoire du processus.
6. Avant `fork` : le tampon serait **copié**, donc écrit deux fois. Avant `exec` : la mémoire est remplacée, donc le contenu serait **perdu**.
