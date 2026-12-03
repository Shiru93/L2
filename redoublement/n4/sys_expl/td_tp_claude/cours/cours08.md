# Cours 8 : Bits, boutisme et couche transport

> **Source :** fin du CM0, et CM8 (diapos 1 à 23) · **À lire avant :** [cours 0](cours00.md) · [tous les cours](../README.md)
>
> ✏️ signale ce que j'ajoute et qui n'est pas dans les CM.

## À la fin, tu sauras

- manipuler les bits d'un entier
- expliquer et corriger un problème de boutisme
- situer UDP, TCP, IP et les ports
- observer des sockets avec `ss` et `socat`

## L'idée en une phrase

**Sur le réseau, il n'y a que des octets dans un ordre convenu ; le port dit à quel processus les donner.**

# Partie A : bits et octets (TD8)

## 1. Entiers de taille fixe

La taille d'un `int` dépend de la machine. Pour le réseau, on prend `uint8_t`, `uint16_t`, `uint32_t`… (`<stdint.h>`), avec les macros `PRIu32` et `SCNu32` (`<inttypes.h>`) :
```c
printf("%" PRIu32 "\n", n);
```
Un entier de n bits non signé va de 0 à 2ⁿ − 1. Signé, en complément à 2 : de −2ⁿ⁻¹ à 2ⁿ⁻¹ − 1.

## 2. Hexadécimal

**Un chiffre hexadécimal = 4 bits ; deux chiffres = un octet.**
```
0x11223344   =   11 | 22 | 33 | 44
                 │              └ octet de poids faible
                 └ octet de poids fort
```

## 3. Opérateurs

| Opérateur | Effet | Exemple |
|---|---|---|
| `n << k` | décale à gauche (× 2ᵏ) | `3 << 2` = 12 |
| `n >> k` | décale à droite (÷ 2ᵏ) | `13 >> 2` = 3 |
| `a & b` | 1 si les deux sont à 1 : **garder** | `0x3A & 0x0F` = 0x0A |
| `a \| b` | 1 si l'un est à 1 : **allumer** | `0x30 \| 0x0A` = 0x3A |
| `a ^ b` | 1 s'ils sont différents : **inverser** | `0x0F ^ 0xFF` = 0xF0 |
| `~a` | inverse tous les bits | |

Le geste de base est **décaler, puis masquer**. Pour le 2ᵉ octet (en partant du poids fort) de `n` :
```c
(n >> 16) & 0xff          /* 0x11223344 → 0x1122 → 0x22 */
```
Division euclidienne par 2ᵏ : quotient `n >> k`, reste `n & ((1u << k) - 1)`.

⚠️ Décaler un entier de 32 bits de 32 ou plus est **indéfini**. Et `1 << 31` déborde un `int` : écris `1u << 31`.

## 4. Boutisme

Un entier de 4 octets est rangé en mémoire dans un certain ordre :

| Adresse | +0 | +1 | +2 | +3 |
|---|---|---|---|---|
| 0x11223344 **gros**-boutiste | 11 | 22 | 33 | 44 |
| 0x11223344 **petit**-boutiste (x86) | 44 | 33 | 22 | 11 |

Vérifié par [08_octets.c](exemples/08_octets.c) :
```
44 33 22 11
11 22 33 44     ← après htonl
```

- L'**ordre réseau** (*network byte order*) est **gros-boutiste**.
- `htons`, `htonl` : de l'hôte vers le réseau, 16 et 32 bits. `ntohs`, `ntohl` : l'inverse.
- Sur une machine gros-boutiste, ces fonctions ne font **rien**.
- Les décalages `<<` et `>>` agissent sur la **valeur** : ils ne dépendent pas du boutisme. Seul le regard octet par octet en mémoire en dépend.
- Un octet seul (`char`, `uint8_t`, texte ASCII) n'a pas de boutisme.

# Partie B : la couche transport (TP8)

## 5. Les couches

| Couche | Transporte | Adresse | Entre |
|---|---|---|---|
| application | messages (HTTP, DNS…) | | programmes |
| **transport** | segments, datagrammes | **port** (16 bits) | **processus** |
| réseau | paquets IP | IPv4 (4 octets), IPv6 (16) | machines |
| liaison | trames | MAC (6 octets) | voisins |
| physique | bits | | interfaces |

Chaque couche **enveloppe** la précédente :
```
┌ Ethernet ┬ IP ┬ UDP ou TCP ┬ données de l'application ┐
│  MAC     │ @IP│   ports    │                          │
└──────────┴────┴────────────┴──────────────────────────┘
```
IP ne garantit ni l'ordre, ni l'arrivée. La couche transport est mise en œuvre par le **système d'exploitation**.

## 6. Ports

| Plage | Nom |
|---|---|
| 0 à 1023 | bien connus, réservés à root (22 ssh, 53 dns, 80 http, 443 https) |
| au-delà | libres ; une partie sert de ports **éphémères** |

Le serveur a un port **fixe et connu** ; celui du client est choisi par le système (éphémère). Le serveur le découvre dans l'en-tête du message reçu (diapo 14).

## 7. UDP et TCP

| | UDP | TCP |
|---|---|---|
| connexion | non | oui |
| unité | datagramme, **limites conservées** | flux d'octets, **sans limites** |
| pertes, ordre | non garantis | réparés |
| coût | minimal (en-tête de 8 octets) | plus lourd |

## 8. Adresses utiles

| Adresse | Sens |
|---|---|
| `127.0.0.0/8` (dont 127.0.0.1) | cette machine (*loopback*) |
| `0.0.0.0`, pour un serveur | « toutes mes adresses » |

`/8` est la longueur du préfixe : le nombre de bits **communs** au réseau. L'adresse du réseau se calcule avec un masque : `ip & masque` (partie A).

## 9. Observer

| Commande | Montre |
|---|---|
| `ip address`, `ip link` | interfaces, adresses IP et MAC |
| `ss -tln`, `ss -uln` | sockets TCP ou UDP en écoute |
| `ss -tn` | connexions TCP |
| `/etc/services` | noms des ports |

`socat A B` relie deux choses, `-` étant le terminal :

| Écriture | Rôle |
|---|---|
| `udp-recv:P` | reçoit des datagrammes sur le port P |
| `udp-send:hôte:P` | en envoie |
| `tcp-listen:P` | attend une connexion TCP |
| `tcp:hôte:P` | se connecte |

## Pièges

- Utiliser `htonl` pour un port (16 bits) : il faut `htons`.
- Croire que `htons` « transforme en texte » : il réordonne des octets.
- Confondre port 80 TCP et port 80 UDP : ce sont deux files différentes.

## Vérifie que tu as compris

Réponds dans ta tête, puis clique.

<details><summary><b>1.</b> Combien d'octets dans <code>0xABCD</code> ? Lequel est de poids fort ?</summary>

> 2, et 0xAB.

</details>

<details><summary><b>2.</b> Calcule <code>(0x12345678 &gt;&gt; 8) &amp; 0xff</code>.</summary>

> 0x56.

</details>

<details><summary><b>3.</b> Comment mettre à zéro les 4 bits de poids faible de <code>n</code> ?</summary>

> `n & ~0xfu` (ou `n >> 4 << 4`).

</details>

<details><summary><b>4.</b> Octets en mémoire de <code>uint16_t x = 258</code> sur x86 ?</summary>

> 258 = 0x0102, donc `02 01`.

</details>

<details><summary><b>5.</b> Quelle couche permet de joindre un processus, et pas seulement une machine ?</summary>

> La couche transport, grâce au port.

</details>

<details><summary><b>6.</b> Pourquoi le client n'a-t-il pas besoin d'un port fixe ?</summary>

> Le serveur lit le port du client dans le message reçu.

</details>

<details><summary><b>7.</b> Que signifie un serveur en écoute sur <code>0.0.0.0:4000</code> ?</summary>

> Il accepte ce qui arrive sur le port 4000, quelle que soit l'adresse locale visée.

</details>

## Pour t'entraîner

- TD : [TD8 bis](../td08_bis/sujet.md) · [TD8 d'origine](../../../../../n4/sys_expl/td/td8/td08_sujet.pdf)
- TP : [TP8 bis](../tp08_bis/sujet.md) · [TP8 d'origine](../../../../../n4/sys_expl/tp/tp8/tp08_sujet.pdf)

[← cours 7](cours07.md) · [cours 9 →](cours09.md)

**Next:** *interroge-moi sur le cours 8 de système* (study-quiz)
