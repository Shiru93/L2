# TD8 bis : bits et boutisme

> Miroir du **TD8** · résumé §1 · sur papier · 1 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 8](../cours/cours08.md)

Opérateurs autorisés : `>> << & | ^ ~` et des constantes. `uint32_t n` est initialisée.

## Exercice 1 : manipulations

Le bit 0 est ici celui de poids **faible**. (Attention, le TD8 numérote depuis le poids fort.)

1. Mettre à 1 le bit 4 de n, sans changer les autres.
2. Mettre à 0 le bit 0.
3. Inverser le bit 31.
4. n est une couleur RVBA (R = octet de poids fort). Extraire V (2ᵉ octet) et B (3ᵉ octet).
5. Construire la couleur à partir de `uint8_t r, v, b, a`. Pourquoi convertir `r` en `uint32_t` avant `<< 24` ?
6. Écrire `int nb_bits(uint32_t n)`, le nombre de bits à 1.
7. Pour n = 0xCAFE4201, calculer à la main les questions 1 à 4 et 6.

## Exercice 2 : adresses IPv4

Une adresse est un `uint32_t` ; `192.168.77.130` a 192 pour octet de poids fort.

1. Écrire `uint32_t masque(int k)`, avec k bits à 1 en tête (0 ≤ k ≤ 32). Quel est le piège pour k = 0 ?
2. Donner les masques /20 et /26 en notation pointée.
3. Écrire `reseau(ip, k)` et `diffusion(ip, k)` (bits d'hôte tous à 0, ou tous à 1).
4. Calculer les deux pour `192.168.77.130`, en /20 puis en /26.
5. `192.168.77.130` et `192.168.70.1` sont-elles dans le même réseau /20 ? Et /26 ?

## Exercice 3 : boutisme

1. `uint32_t n = 0xCAFE4201;` sur une machine **petit-boutiste** : écrire les 4 octets en mémoire, par adresses croissantes.
2. Une machine petit-boutiste envoie `uint16_t x = 300` sans conversion. Que lit une machine gros-boutiste ?
3. Écrire `int petit_boutiste(void)`, qui renvoie 1 si la machine l'est.
4. Écrire `put32(uint8_t *d, uint32_t n)` et `uint32_t get32(const uint8_t *s)` en ordre réseau, **sans** `htonl` et sans tester le boutisme.
5. Un étudiant écrit `*(uint32_t *) d = htonl(n);` avec `d` au milieu d'un message. Quel risque ?
