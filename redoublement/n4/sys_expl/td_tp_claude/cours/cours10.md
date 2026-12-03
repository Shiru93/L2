# Cours 10 : TCP, poll, DNS

> **Source :** suite du CM9, et CM11 · **À lire avant :** [cours 9](cours09.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- écrire un client et un serveur TCP
- savoir où s'arrête un message dans un flux
- attendre plusieurs sources avec `poll`
- trouver une adresse avec `getaddrinfo`

> Le **CM10** n'est pas dans ton dépôt. Ce cours s'appuie donc sur le CM9, le CM11 et les sujets des TD10 et TP10.

## L'idée en une phrase

**TCP transporte un flux d'octets fiable mais sans séparations : c'est ton protocole qui doit dire où finit chaque message.**

## 1. Les étapes de TCP

```mermaid
sequenceDiagram
    participant C as SE du client
    participant S as SE du serveur
    Note over C,S: connexion (3 poignées de main)
    C->>S: je veux échanger
    S->>C: ok
    C->>S: ok reçu
    Note over C,S: échanges : flux d'octets dans les deux sens
    C->>S: FIN
    S->>C: bien reçu
    S->>C: FIN
    C->>S: bien reçu
```
Les **systèmes** s'occupent de tout : numéros de séquence, accusés de réception, réémission après un délai, fenêtre glissante (CM9, diapos 20 à 24).

## 2. Serveur et client

| Serveur | Client |
|---|---|
| `socket(AF_INET, SOCK_STREAM, 0)` | `socket(AF_INET, SOCK_STREAM, 0)` |
| `bind` : mon port | |
| `listen` : j'écoute | |
| `accept` : **nouvelle socket** pour ce client | `connect` : adresse du serveur |
| `read` / `write` sur la nouvelle socket | `write` / `read` |
| `close` de la nouvelle socket | `close` |

```
 client 1 ──────────► s1  ┐
 client 2 ──────────► s2  ├─ une socket par client (accept)
                          ┘
 nouveaux clients ──► ecoute   (ne sert QU'à accepter)
```

Programmes complets, testés ensemble (`41` donne `42`) : [10_serveur_incp_tcp.c](exemples/10_serveur_incp_tcp.c) et [10_client_incp_tcp.c](exemples/10_client_incp_tcp.c).

Deux options utiles :
- `SO_REUSEADDR` : relancer tout de suite le serveur sur le même port ;
- ✏️ *ajout :* `signal(SIGPIPE, SIG_IGN)` : ne pas mourir si un client part pendant qu'on lui écrit.

## 3. `read` sur une socket TCP

| Valeur | Sens |
|---|---|
| > 0 | quelques octets, **nombre imprévisible** |
| 0 | l'autre a fermé |
| −1 | erreur |

Le serveur écrit `abc` puis `def`. Le client peut lire `abcdef`, ou `ab` puis `cdef`, ou `a`, `bcd`, `ef`… Aucun lien entre les `write` d'un côté et les `read` de l'autre.

## 4. Où s'arrête le message ?

| Stratégie | Le lecteur… | Exemple |
|---|---|---|
| taille fixe | lit exactement k octets | INCP |
| fermeture | lit jusqu'à `read` = 0 | HTTP/1.0 |
| délimiteur | lit jusqu'à `'\n'`, une ligne vide… | en-têtes HTTP |
| longueur annoncée | lit l'en-tête, puis k octets | `Content-Length` |

**Choisir :** la taille est-elle toujours la même ? → fixe. Le contenu ne peut-il pas contenir un certain octet ? → délimiteur. C'est le dernier message ? → fermeture. Sinon → longueur annoncée.

### La fonction à connaître par cœur
```c
ssize_t exact_read(int fd, void *buf, size_t n)
{
	size_t total = 0;
	while (total < n) {
		ssize_t r = read(fd, (char *) buf + total, n - total);
		if (r < 0)
			return -1;
		if (r == 0)
			break;             /* fermé avant la fin */
		total += r;
	}
	return total;
}
```
Trois détails qui comptent : écrire à `buf + total`, demander `n - total`, sortir si `r == 0`. L'appelant vérifie que le retour vaut bien `n`.

### En-tête de taille fixe
Structure très courante (TD10) : d'abord quelques octets fixes (`statut`, `longueur`), puis le corps. Le statut permet d'annoncer une erreur **avant** tout contenu.

Un code inconnu doit en général faire **fermer** la connexion : on ne sait plus où commence le message suivant.

## 5. Plusieurs clients

Avec un seul fil, un client lent bloque tous les autres : le serveur dort dans `read`, les suivants attendent `accept`.

| Solution | Principe | Attention à |
|---|---|---|
| un thread par client | `accept`, puis `pthread_create` et `pthread_detach` | données partagées → mutex |
| `poll` | un seul fil surveille tout | ne jamais bloquer |

Pour passer la socket à un thread : un `int` (ou une structure) **sur le tas**, que le thread libère.

## 6. `poll`

Problème : lire au clavier **et** dans une socket. Un `read` sur l'un empêche de voir l'autre.

```c
struct pollfd p[2] = {
	{ .fd = 0,    .events = POLLIN },
	{ .fd = sock, .events = POLLIN }
};
int r = poll(p, 2, delai);      /* ms ; -1 : sans limite */
```

| `r` | Sens |
|---|---|
| > 0 | nombre de descripteurs prêts |
| 0 | délai écoulé |
| −1 | erreur |

- `events` : ce que **tu demandes**. `revents` : ce qui **est arrivé**. On teste `revents`.
- `POLLHUP` signale que l'autre a raccroché. Il n'est pas dans `events`, mais apparaît dans `revents`. Sous Linux, une fin de fichier peut donner POLLHUP **sans** POLLIN : on teste `POLLIN | POLLHUP` (diapo 46).
- Puis on fait **un** `read`. S'il renvoie 0 : `close`, et `fd = -1` pour que `poll` ignore la case.

[10_poll.c](exemples/10_poll.c) attend une ligne pendant 2 secondes au plus : il affiche `trop tard`, ou le nombre d'octets.

## 7. DNS (CM11)

Le DNS associe un **nom** à une ou plusieurs **adresses IP**. Un nom se lit **de droite à gauche** :

```mermaid
graph LR
    R["serveur racine"] -->|"délègue fr"| F["serveur de fr"]
    F -->|"délègue univ-paris13.fr"| U["serveur de univ-paris13.fr"]
    U -->|répond| A["adresse de galilee.univ-paris13.fr"]
```
- Ton programme interroge le **résolveur** du système, qui regarde d'abord `/etc/hosts`, puis demande à un serveur **récursif**. Les réponses sont mises en **cache**.
- Protocole DNS : UDP, port 53.
- Types vus : `A` (adresse IPv4), `NS` (serveur faisant autorité), `CNAME` (alias). `dig nom` les affiche.

## 8. IPv6

16 octets, écrits en 8 groupes de 4 chiffres hexadécimaux.
- Les zéros de tête d'un groupe s'omettent.
- **Une seule** suite de groupes nuls s'écrit `::`.
- `::1` = loopback ; `fe80::/10` = lien local ; `2000::/3` = Internet.

## 9. `getaddrinfo`

Elle traduit nom et service en une **liste chaînée** de `sockaddr` prêtes à l'emploi (IPv4 et IPv6). On essaie chaque adresse jusqu'à réussir :
```c
struct addrinfo *res, hints = { .ai_socktype = SOCK_STREAM };
int st = getaddrinfo(hote, "1234", &hints, &res);
if (st != 0) { fprintf(stderr, "%s\n", gai_strerror(st)); exit(2); }
int s = -1;
for (struct addrinfo *c = res; c != NULL; c = c->ai_next) {
	s = socket(c->ai_family, c->ai_socktype, c->ai_protocol);
	if (s < 0)
		continue;
	if (connect(s, c->ai_addr, c->ai_addrlen) == 0)
		break;          /* réussi */
	close(s);
	s = -1;
}
freeaddrinfo(res);
if (s < 0) { /* aucune adresse n'a marché */ }
```
- Succès = **0**. Erreur : `gai_strerror`, pas `perror`.
- Garder `res` intact pour `freeaddrinfo`.

> La diapo 20 dit que `getaddrinfo` était **hors programme** de l'examen en 2022-2023. Mais le README de tes révisions N4 la cite parmi ce qui tombe au P2. Vérifie le programme de cette année.

## Pièges

- Lire ou écrire sur la socket **d'écoute** au lieu de celle d'`accept`.
- Un seul `read` pour un message de taille connue.
- Tester `events` au lieu de `revents`.
- Envoyer sous mutex : un client lent bloque tout le monde.
- Voir les pièges 9, 12 et 13 de la [fiche](../../fiche_methodes_claude/2_Fiche_Methodes_Pieges.md).

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Combien de sockets a un serveur TCP avec 3 clients connectés ?</summary>

> 4 : celle d'écoute et une par client.

</details>

<details><summary><b>2.</b> Que signifie <code>read</code> = 0 sur une socket TCP ?</summary>

> L'autre côté a fermé sa connexion.

</details>

<details><summary><b>3.</b> Pourquoi TCP a-t-il besoin d'<code>exact_read</code>, et pas UDP ?</summary>

> Un `read` TCP peut renvoyer une partie du message ; un `recvfrom` UDP reçoit le datagramme entier.

</details>

<details><summary><b>4.</b> Quel découpage pour un message pouvant contenir n'importe quel octet, suivi d'autres ?</summary>

> Longueur annoncée.

</details>

<details><summary><b>5.</b> Quand <code>poll</code> renvoie-t-il 0 ?</summary>

> Quand le délai est écoulé sans événement.

</details>

<details><summary><b>6.</b> Pourquoi mettre <code>fd = -1</code> après une fermeture ?</summary>

> `poll` ignore les descripteurs négatifs ; sinon il reviendrait sans cesse (POLLNVAL).

</details>

<details><summary><b>7.</b> <code>fe80::a::1</code> est-elle une adresse valide ?</summary>

> Non, `::` ne peut apparaître qu'une fois.

</details>

<details><summary><b>8.</b> Que fait <code>getaddrinfo</code> que <code>inet_pton</code> ne fait pas ?</summary>

> Elle résout les **noms**, et renvoie plusieurs adresses, IPv4 et IPv6.

</details>

## Pour t'entraîner

- TD : [TD10 bis](../td10_bis/sujet.md) · [TD10 d'origine](../../../../../n4/sys_expl/td/td10/td10_sujet.pdf)
- TP : [TP10 bis](../tp10_bis/sujet.md) · [TP10 d'origine](../../../../../n4/sys_expl/tp/tp10/tp10_sujet.pdf)

[← cours 9](cours09.md)

**Next:** *interroge-moi sur le cours 10 de système* (study-quiz)
