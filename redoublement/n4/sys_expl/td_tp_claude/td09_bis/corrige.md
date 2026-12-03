# TD9 bis : corrigé

## Ex. 1
1. L'adresse IP et le port du serveur. Le serveur récupère l'adresse du client avec les deux derniers arguments de `recvfrom`.
2. Serveur : `socket`, `bind`, puis en boucle `recvfrom`, `sendto`. Client : `socket`, `sendto`, `recvfrom`, `close`. Le serveur a besoin d'un port **connu** ; le client reçoit un port éphémère à son premier `sendto`.
3. Il reçoit 2 octets, 0x31 et 0x32. S'il n'en lit qu'un : 0x31, soit **49 dés**.
4. Port : oui. Les autres : **non**, un octet seul n'a pas de boutisme.
5. Il attend pour toujours. Solution : `poll` avec un délai, puis renvoi (un nombre limité de fois).
6. Il y aura deux réponses. Le client peut prendre la première pour la réponse d'une requête **suivante**. Il faut un **numéro de requête**, recopié dans la réponse.

## Ex. 2 ([padding.c](corrige/padding.c))
1. `s1` : c en 0, **1 perdu**, s en 2, t en 4 à 8, **7 perdus**, n en 16, d en 24, **7 perdus**. Taille **32**, alignement 8.
   `s2` : a en 0, **2 perdus**, b en 4, z en 8 à 10, **1 perdu**. Taille **12**, alignement 4.
2. n, s, c, t, d : 8 + 2 + 1 + 5 + 1 = 17, arrondi à **24**.
3. Pour que, dans un tableau, la case suivante soit elle aussi alignée.

## Ex. 3 ([releve.c](corrige/releve.c), valgrind sans erreur)
1. `lieu` est une **adresse**, qui n'a de sens que chez l'expéditeur ; le boutisme n'est pas converti ; le remplissage dépend de la machine et du compilateur ; la taille d'un pointeur aussi.
2. station (2), temp (2), date (4), longueur (1), lieu (longueur). Entiers en ordre réseau.
3 et 4. Voir le code. Un `int16_t` négatif passe par `(uint16_t)` avant `htons`, et revient par un cast inverse.
5. `02 01 ff c7 00 00 03 e8 05 42 72 65 73 74`
6. On copierait 200 octets situés **après** les données reçues : des restes d'un message précédent (fuite d'informations), ou une lecture hors du tableau (plantage possible) si le tampon est trop petit. Une longueur reçue se compare **toujours** au nombre d'octets reçus.
