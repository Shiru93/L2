# TP0 bis : corrigé

1. [args_envers.c](corrige/args_envers.c). Sans argument : 1 octet, le `'\n'`.
2. [variable.c](corrige/variable.c). Le piège : `strncmp` sur la longueur du nom ne suffit pas, il faut **aussi** vérifier que le caractère suivant est `=`.
3. [inventaire.c](corrige/inventaire.c). `.` et `..` sont toujours là (et `readdir` les renvoie).
4. [plus_longue.c](corrige/plus_longue.c). On **échange les deux pointeurs** (et les deux capacités) au lieu de copier. `realloc` passe par une variable temporaire : en cas d'échec, l'ancien bloc existe toujours et doit être libéré.
