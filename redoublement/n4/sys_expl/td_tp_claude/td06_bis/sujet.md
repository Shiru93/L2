# TD6 bis : lire et écrire des octets

> Miroir du **TD6** · résumé §6 · sur papier · 1 h 15 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 6](../cours/cours06.md)

Seuls `read` et `write` sont autorisés, pas stdio. `EOF` vaut −1, et `isspace` de `<ctype.h>` est disponible.

## Exercice 1 : fonctions de lecture

1. `int lire_octet(int fd);` renvoie l'octet suivant (0 à 255) ou EOF. Que se passerait-il, dans un fichier contenant l'octet 0xFF, avec un `char` signé ?
2. `int lire_mot(int fd, char *buf, size_t size);` saute les blancs, lit un mot (suite de non-blancs) et stocke au plus `size - 1` caractères, plus `'\0'`. Le surplus du mot est lu et ignoré. Renvoie la longueur **stockée**, ou EOF s'il n'y a plus de mot.
3. `long compter_mots(int fd);` compte les mots **sans tableau**.
4. `int lire_int(int fd, int *n);` lit un entier **avec signe** (`-42`, `+7`, `12`). Renvoie 1, 0 (pas un entier) ou EOF. Pour l'entrée `12abc`, qu'est devenu le `a` ?
5. `int lire_u16_gros(int fd, uint16_t *n);` lit 2 octets **gros-boutistes**, sur une machine de boutisme inconnu. Pourquoi `read(fd, n, 2)` ne convient-il pas ?

## Exercice 2 : un tampon d'écriture

```c
#define SZ 8
static char tampon[SZ];
static size_t nb = 0;      /* octets en attente */
int vider(void);           /* écrit le tampon sur 1 ; 0 ou EOF */
int ecrire_octet(int c);   /* renvoie l'octet écrit ou EOF */
```

`ecrire_octet` range l'octet, et vide le tampon quand il est plein **ou** après un `'\n'` (mode ligne).

1. Écris `vider`, en tenant compte du fait que `write` peut écrire moins que demandé.
2. Écris `ecrire_octet`.
3. On écrit octet par octet `bonjour tout le monde\nfin`, puis on appelle `vider()`. Combien de `write` ? Avec quel contenu ?
4. Même question en mode *fully buffered*.
5. Le processus est tué par SIGKILL juste avant le dernier `vider()`. Qu'est-ce qui est perdu ?
6. Pourquoi faut-il appeler `vider()` avant un `fork` ? Et avant un `exec` ?
