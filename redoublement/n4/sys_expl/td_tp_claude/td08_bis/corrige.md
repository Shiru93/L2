# TD8 bis : corrigé

Tout est dans [bits.c](corrige/bits.c) (exécuté).

## Ex. 1
1. `n | 1u << 4` · 2. `n & ~1u` · 3. `n ^ 1u << 31`
4. V = `n >> 16 & 0xff` ; B = `n >> 8 & 0xff`.
5. `(uint32_t) r << 24 | (uint32_t) v << 16 | (uint32_t) b << 8 | a`. Sinon `r` est promu en `int` **signé**, et `r << 24` déborde dès que r ≥ 128 (comportement indéfini).
6. Boucle `for (; n != 0; n >>= 1) c += n & 1;`
7. 0xCAFE4211 · 0xCAFE4200 · 0x4AFE4201 · V = 0xFE, B = 0x42 · **14** bits.

## Ex. 2
1. `k == 0 ? 0 : ~(uint32_t) 0 << (32 - k)`. Pour k = 0, décaler un entier de 32 bits de 32 est **indéfini**.
2. /20 : `255.255.240.0` ; /26 : `255.255.255.192`.
3. `ip & masque(k)` et `ip | ~masque(k)`.
4. /20 : `192.168.64.0` et `192.168.79.255` ; /26 : `192.168.77.128` et `192.168.77.191`.
5. /20 : **oui** (70 est entre 64 et 79). /26 : **non**.

## Ex. 3
1. `01 42 fe ca`.
2. 300 = 0x012C, envoyé `2c 01`, lu 0x2C01 = **11265**.
3. Regarder le premier octet de `uint16_t n = 1`, avec `memcpy` : 1 sur une machine petit-boutiste.
4. `d[0] = n >> 24; d[1] = n >> 16; d[2] = n >> 8; d[3] = n;` et l'inverse avec des `<<`. Les décalages agissent sur la **valeur**, pas sur la mémoire.
5. `d` n'est peut-être pas **aligné** sur 4 : indéfini. Utiliser `memcpy`.
