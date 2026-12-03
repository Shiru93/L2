# Cours 9 : UDP, protocoles et sérialisation

> **Source :** CM8 (diapos 24 à 58) et début du CM9 · **À lire avant :** [cours 8](cours08.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- écrire un client et un serveur UDP
- spécifier un protocole applicatif
- calculer alignement et remplissage
- sérialiser une structure

## L'idée en une phrase

**Un protocole dit exactement quels octets circulent, dans quel ordre, et qui parle quand ; le code ne fait que l'appliquer.**

## 1. Spécifier un protocole

Même « envoyer un entier » est ambigu (CM8, diapos 26 à 28). Il faut fixer :

| Question | Réponse d'INCP |
|---|---|
| transport et port | UDP ou TCP, port 1234 |
| format des données | entier non signé, 4 octets, ordre réseau |
| déroulement | le client envoie n, le serveur répond n + 1 |

Ajoute toujours : **que faire en cas d'erreur ?**

## 2. Une socket est un fichier

```c
int sock = socket(AF_INET, SOCK_DGRAM, 0);   /* UDP sur IPv4 */
```
Elle renvoie un descripteur. Comme avec les fichiers : tester, utiliser, `close`.

## 3. La `sockaddr` : une adresse et un port

```c
struct sockaddr_in sa = {
	.sin_family = AF_INET,
	.sin_port = htons(1234),                 /* ordre réseau */
	.sin_addr.s_addr = htonl(INADDR_ANY)     /* 0.0.0.0 */
};
```

| Côté | Contient | Comment remplir l'adresse |
|---|---|---|
| serveur | **son** port | `htonl(INADDR_ANY)` |
| client | l'adresse et le port **du serveur** | `inet_pton(AF_INET, texte, &sa.sin_addr)`, qui doit renvoyer **1** |

Le cast `(struct sockaddr *) &sa` est nécessaire, car les fonctions acceptent IPv4 **et** IPv6. D'où aussi la taille, passée à part.

## 4. Le déroulement

```mermaid
sequenceDiagram
    participant C as Client
    participant S as Serveur
    Note over S: socket, bind (port 1234)
    Note over S: recvfrom : dort
    Note over C: socket
    C->>S: sendto(requête)
    Note over C: le noyau choisit un port éphémère
    Note over S: recvfrom remplit l'adresse du client
    S->>C: sendto(réponse, adresse du client)
    Note over C: recvfrom, close
```

Le cœur du serveur ([09_serveur_incp.c](exemples/09_serveur_incp.c)) :
```c
for (;;) {
	struct sockaddr_in clt;
	socklen_t sl = sizeof(clt);      /* à CHAQUE tour */
	uint32_t n;
	if (recvfrom(sock, &n, 4, 0, (struct sockaddr *) &clt, &sl) != 4)
		continue;
	n = htonl(ntohl(n) + 1);
	if (sendto(sock, &n, 4, 0, (struct sockaddr *) &clt, sl) < 0)
		perror("sendto");
}
```
Test : envoyer `00 00 00 29` (41) renvoie `00 00 00 2a` (42).

- Les deux derniers arguments de `recvfrom` sont l'**enveloppe** : l'adresse de l'expéditeur.
- `sl` est lu **et** écrit : il doit être initialisé, et remis à jour à chaque tour.
- Un client qui n'a pas besoin de cette adresse passe `NULL, NULL`.

## 5. Ce qu'UDP ne fait pas

| Problème | Conséquence | Remède dans le protocole |
|---|---|---|
| perte | le client attend pour toujours | délai (`poll`), puis renvoi |
| doublon | deux réponses | numéro de requête |
| désordre | réponses mélangées | numéro de requête |
| taille | un message trop long pour ton tampon est **coupé** | vérifier la taille reçue |

*(✏️ La colonne des remèdes est un ajout.)*

## 6. Servir plusieurs clients

Si traiter une requête est long, les autres attendent. Solution : **un thread par requête** (TP9).

- Le thread initial fait tous les `recvfrom`.
- Il donne à chaque thread **sa propre** structure, allouée sur le tas : requête, adresse du client, socket.
- Le thread répond, puis fait `free`.
- `pthread_detach(t)` : personne ne fera `join`, et ses ressources sont rendues à sa mort.

Pourquoi le tas ? Une variable locale de la boucle serait réécrite par la requête suivante : c'est le piège de l'indice du [cours 3](cours03.md).

## 7. Alignement et remplissage

Le processeur lit mieux un entier de k octets à une adresse multiple de k. Le compilateur ajoute donc des octets inutilisés (*padding*).

**Méthode** (gcc, x86-64) :
1. Place chaque champ à la prochaine adresse **multiple de sa taille** (pour un tableau : celle d'un élément).
2. Alignement de la structure = le **plus grand** de ses champs.
3. Arrondis la taille totale à un multiple de cet alignement.

Sur `struct foo { uint32_t n; char c; uint32_t m; };` (CM9, diapo 9) :
```
octet  0  1  2  3 │ 4 │ 5  6  7 │ 8  9 10 11
       n  n  n  n │ c │ ·  ·  · │ m  m  m  m      taille 12, dont 3 perdus
```

## 8. Sérialiser

**On n'envoie jamais une `struct` telle quelle** (diapo 12) : remplissage, boutisme et pointeurs dépendent de la machine. On fixe un ordre, et on range les octets un champ après l'autre.

Protocole choisi : n (4), m (4), c (1), soit 9 octets. [09_foo.c](exemples/09_foo.c) affiche :
```
struct (12 octets) : 7f 00 00 00 41 00 00 00 34 02 00 00
message (9 octets) : 00 00 00 7f 00 00 02 34 41
```

La version du cours (diapo 16) :
```c
void htonfoo(const struct foo *src, uint8_t *dest)
{
	*((uint32_t *) dest) = htonl(src->n);
	*((uint32_t *) dest + 1) = htonl(src->m);
	*(dest + 2 * sizeof(uint32_t)) = src->c;
}
```
La version avec `memcpy`, dont le principe est à la diapo 18 :
```c
	uint32_t n = htonl(src->n), m = htonl(src->m);
	memcpy(dest, &n, 4);
	memcpy(dest + 4, &m, 4);
	memcpy(dest + 8, &src->c, 1);
```

> ✏️ **Ma remarque.** La première écriture suppose que `dest` est bien aligné. Avec un champ de 1 octet **avant** un entier, ce ne serait plus le cas. `memcpy` marche toujours : c'est celle que j'utilise dans les corrigés.

### Chaînes de caractères

| Choix | Avantage | Inconvénient |
|---|---|---|
| taille fixe | simple | gaspille, limite |
| longueur + octets | souple | il faut **vérifier** la longueur reçue |
| délimiteur (`'\0'`) | simple | lire octet par octet en TCP |

À la réception, vérifie **toujours** que la longueur annoncée est cohérente avec le nombre d'octets reçus.

## Pièges

- Oublier `htons` sur le port : le serveur écoute sur un autre port.
- `sizeof(struct)` comme taille de message.
- `sendto` sans `ntohl`/`htonl` autour du calcul.
- `strlen` sur un message reçu : il n'y a pas forcément de `'\0'`.
- Voir les pièges 11 et 12 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Pourquoi le client UDP n'appelle-t-il pas <code>bind</code> ?</summary>

> Le noyau lui donne un port éphémère au premier `sendto`.

</details>

<details><summary><b>2.</b> Que renvoie <code>inet_pton</code> en cas de succès ?</summary>

> 1.

</details>

<details><summary><b>3.</b> À quoi servent les deux derniers arguments de <code>recvfrom</code> ?</summary>

> À récupérer l'adresse et le port de l'expéditeur, pour lui répondre.

</details>

<details><summary><b>4.</b> Taille de <code>struct { char a; uint16_t b; char c; }</code> ?</summary>

> 6 : a en 0, b en 2 et 3, c en 4, plus 1 octet final (alignement 2).

</details>

<details><summary><b>5.</b> Pourquoi ne pas envoyer un <code>int</code> ?</summary>

> Sa taille et son boutisme dépendent de la machine. On envoie un `uint32_t` en ordre réseau.

</details>

<details><summary><b>6.</b> Deux datagrammes de 10 octets peuvent-ils être reçus en un seul <code>recvfrom</code> de 20 octets ?</summary>

> Non, UDP conserve les limites.

</details>

<details><summary><b>7.</b> Faut-il convertir un <code>uint8_t</code> avec <code>htons</code> ?</summary>

> Non.

</details>

## Pour t'entraîner

- TD : [TD9 bis](../td09_bis/sujet.md) · [TD9 d'origine](../../../../../n4/sys_expl/td/td9/td09_sujet.pdf)
- TP : [TP9 bis](../tp09_bis/sujet.md) · [TP9 d'origine](../../../../../n4/sys_expl/tp/tp9/tp09_sujet.pdf)

[← cours 8](cours08.md) · [cours 10 →](cours10.md)

**Next:** *interroge-moi sur le cours 9 de système* (study-quiz)
