# TD9 bis : UDP et sérialisation

> Miroir du **TD9** · résumé §8-9 · sur papier · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 9](../cours/cours09.md)

## Exercice 1 : le protocole DÉ

Au-dessus d'UDP, port 4646. Le client envoie 1 octet : le nombre de dés (1 à 100). Le serveur renvoie un datagramme contenant autant d'octets, chacun entre 1 et 6.

1. De quoi le client a-t-il besoin pour envoyer sa requête ? Comment le serveur connaît-il l'adresse de réponse ?
2. Mets dans l'ordre, pour chacun des deux : `bind`, `sendto`, `recvfrom`, `socket`, `close`. Qui appelle `bind`, et pourquoi pas l'autre ?
3. Le client envoie `"12"` en texte ASCII au lieu de l'octet 12. Que comprend le serveur ?
4. Faut-il un `htons` pour le port ? Pour le nombre de dés ? Pour les résultats ?
5. Le client attend dans `recvfrom`, mais la réponse est perdue. Que se passe-t-il ? Propose une solution.
6. Le client renvoie alors sa requête, mais la première réponse n'était qu'en retard. Quel problème ? Que faut-il ajouter au protocole ?

## Exercice 2 : alignement

Hypothèses du TD9 (entiers de 2, 4, 8 octets alignés sur 2, 4, 8 ; structure alignée sur le plus contraignant de ses membres).

```c
struct s1 { char c; uint16_t s; char t[5]; uint64_t n; char d; };
struct s2 { uint16_t a; uint32_t b; char z[3]; };
```

1. Pour chacune : position de chaque champ, octets perdus, taille.
2. Réordonne les champs de `s1` pour qu'elle soit la plus petite possible. Taille ?
3. Pourquoi y a-t-il du remplissage **à la fin** ? (Pense à un tableau.)

## Exercice 3 : relevés météo

```c
struct releve {
	uint16_t station;
	int16_t temp;       /* en dixièmes de degré : -57 vaut -5,7 °C */
	uint32_t date;
	char *lieu;         /* chaîne sur le tas */
};
```

1. Pourquoi `sendto(s, &r, sizeof(r), ...)` n'a-t-il **aucun** sens ici ? (Au moins trois raisons.)
2. Propose un format de message, où la longueur du lieu tient sur 1 octet et où le `'\0'` n'est pas envoyé.
3. Écris `int htonreleve(const struct releve *src, uint8_t *dest);`, qui renvoie la taille du message ou −1.
4. Écris `int ntohreleve(const uint8_t *src, size_t n, struct releve *dest);`, où n est le nombre d'octets **reçus**. Renvoie −1 si le message est incohérent.
5. Donne en hexadécimal le message pour station 513, −5,7 °C, date 1000, « Brest ».
6. Un attaquant envoie un message de 9 octets annonçant un lieu de 200 octets. Que se passe-t-il si on ne vérifie rien ?
