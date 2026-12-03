# TD10 bis : corrigé

## Ex. 1 ([lecture_tcp.c](corrige/lecture_tcp.c))
1. `bonjour`, `bon`, `bonjourmonde`, `bonjourmo`… TCP transporte un **flux d'octets**, il ne garde pas les limites des `write`.
2 et 3. Voir le code. `lire_ligne` lit octet par octet : sinon elle pourrait prendre le début de la ligne suivante.
4. a) **taille fixe** (par exemple 2 × 4 octets) ; b) **délimiteur** `'\n'`, qu'un pseudo ne contient pas ; c) **longueur annoncée** (binaire, et connexion réutilisée) ; d) **fermeture** (longueur inconnue et rien après) ; e) **longueur annoncée** (aucun délimiteur sûr).

## Ex. 2 (code complet : [TP10 bis](../tp10_bis/corrige/serveur_dico.c))
1. Lire : `1`, lclé (1), clé. Écrire : `2`, lclé (1), clé, lval (2, ordre réseau), valeur. Réponse : statut (1), lval (2), valeur.
2. `01 04 63 68 61 74`
3. `read` renvoie 0 : le client a fermé.
4.
```c
uint8_t e[2];
char cle[256];
if (exact_read(s, e, 2) != 2 || exact_read(s, cle, e[1]) != e[1])
	return -1;
cle[e[1]] = '\0';   /* e[1] <= 255, donc la case existe */
```
5. On ne connaît pas la longueur de cette requête : impossible de savoir où commence la suivante. On est **désynchronisé**.
6. Un autre thread peut remplacer la valeur (et faire `free`) entre les deux. Il faut **copier** la valeur sous mutex, puis envoyer la copie et la libérer.
7. `write` peut bloquer longtemps sur un client lent : tous les autres attendraient le mutex.

## Ex. 3 ([poll2.c](corrige/poll2.c))
1. Il teste `events` au lieu de **`revents`** ; il ignore **POLLHUP** ; `n` n'est pas testé (fin de fichier ou erreur) et la boucle ne s'arrête jamais ; `%s` sur un tampon **sans `'\0'`**. (Le retour de `poll` n'est pas testé non plus.)
2. On resterait bloqué sur t0, muet, alors que t1 a des données.
4. `poll` revient **immédiatement** à chaque tour avec POLLHUP sur le tube terminé : c'est une attente active. Les descripteurs négatifs sont ignorés.
