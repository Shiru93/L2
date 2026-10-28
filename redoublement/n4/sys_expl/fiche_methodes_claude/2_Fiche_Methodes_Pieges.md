# Système et Réseaux : fiche de révision (méthodes et pièges)

> La fiche à relire la veille et le matin du partiel. Les prototypes sont fournis à l'examen : ici, on retient **comment s'en servir**.

---

## 🧠 1. Ce que renvoient les appels (source n° 1 d'erreurs)

| Appel | Succès | Échec | Remarque |
|---|---|---|---|
| `fork` | 0 dans l'enfant, PID de l'enfant dans le parent | −1 | |
| `wait` | PID de l'enfant mort | −1 (**plus d'enfant**) | `while (wait(NULL) != -1);` |
| `exec*` | **ne revient jamais** | −1 | le code après exec = cas d'erreur |
| `pthread_create`, `pthread_join` | **0** | ≠ 0 | test `!= 0` |
| `sem_*`, `pthread_mutex_*` | 0 | ≠ 0 | |
| `open`, `socket`, `accept` | descripteur ≥ 0 | −1 | |
| `read` | nb d'octets lus (≤ demandé) | −1 | **0 = fin de fichier / connexion fermée** |
| `write` | nb d'octets écrits (≤ demandé) | −1 | |
| `bind`, `listen`, `connect`, `pipe`, `dup2` | 0 (ou newfd pour dup2) | −1 | **toujours tester bind et connect** |
| `inet_pton` | **1** | 0 (texte invalide) ou −1 | |
| `getaddrinfo` | **0** | code ≠ 0 | message avec `gai_strerror`, pas `perror` |
| `poll` | nb de descripteurs prêts | −1 | 0 = délai expiré |

## 🔢 2. Constantes à connaître

- descripteurs : **0** = stdin, **1** = stdout, **2** = stderr ; `tube[0]` = lecture, `tube[1]` = écriture ;
- permissions : r = 4, w = 2, x = 1 ; `0644` = rw-r--r-- ; on retire l'**umask** (022 en général) ;
- port : 16 bits non signé (0 à 65535), gros-boutiste ; < 1024 réservé à root ; 22 ssh, 53 dns (UDP), 80 http, 443 https ;
- IPv4 sur 4 octets, IPv6 sur 16 octets, MAC sur 6 octets ;
- `htons`/`ntohs` pour les ports (16 bits), `htonl`/`ntohl` pour les entiers de 32 bits.

---

## 🛠️ 3. Méthodes

### M1 : arbre des processus / nombre d'affichages
1. Dessiner P0. Pour **chaque** processus, dérouler le code. À chaque `fork`, l'enfant **repart juste après le fork**, avec les **mêmes valeurs** (y compris l'indice de boucle).
2. Noter les affichages et la fin de chaque processus : `return`, `exit`, `kill`, ou `exec` (le processus **devient** un autre programme, avec le même PID).
3. En fonction de n : écrire une **récurrence**, puis vérifier sur n = 1 et n = 2.
4. Ne pas oublier les cas pièges : `kill` du parent, `exec` qui relance le même programme avec d'autres arguments, et le code après un `exec` (jamais atteint si l'exec réussit).

### M2 : paralléliser un calcul avec dépendances
1. **Graphe de dépendances** (une flèche = « utilise le résultat de »).
2. Les branches indépendantes vont dans des threads ; le thread initial fait aussi une part du travail (sauf si l'énoncé l'interdit).
3. Pour chaque dépendance entre threads : un `sem_t` **initialisé à 0**, un `post` après le producteur, un `wait` avant le consommateur. Si une valeur est utilisée k fois : k `post`. Si le producteur est un thread qui se termine : `pthread_join` suffit.
4. Données : une `struct` dont on passe l'adresse (sur la pile de `main` si `main` fait `join`, sinon sur le tas).
5. Résultat d'un thread : `malloc` + `return` ; côté appelant, `pthread_join(t, &r)` puis `free`.
6. Affichages concurrents : un mutex autour de chaque `printf`.
7. **Détruire** sémaphores et mutex, et **libérer** toute la mémoire.

### M3 : problème de synchronisation « avec une histoire » (cuisinier, coiffeur, oracle…)
1. Lister les **variables partagées** : chaque accès se fait sous **mutex**.
2. Lister les **attentes** (« X attend que Y … ») : un **sémaphore** par type d'événement. Valeur initiale = nombre d'événements déjà disponibles au départ (souvent 0).
3. Vérifier qu'on **ne s'endort jamais sur un sémaphore en tenant un mutex dont l'autre a besoin** pour faire le `post` (sinon deadlock).
4. Vérifier le **parallélisme** : les tâches longues (manger, coiffer, cuisiner, calculer) se font **hors** du mutex.
5. Faire tourner à la main un scénario défavorable (deux threads arrivent en même temps).

### M4 : écrire `cmd1 | cmd2` en C
`pipe` → `fork` → (enfant 1 : `close(t[0])`, `dup2(t[1], 1)`, `close(t[1])`, `exec`) → `fork` → (enfant 2 : `close(t[1])`, `dup2(t[0], 0)`, `close(t[0])`, `exec`) → **parent : `close` des deux bouts** → `wait` ×2.

### M5 : serveur et client
| Serveur UDP | Client UDP | Serveur TCP | Client TCP |
|---|---|---|---|
| `socket(AF_INET, SOCK_DGRAM, 0)` | `socket(…DGRAM…)` | `socket(AF_INET, SOCK_STREAM, 0)` | `socket(…STREAM…)` |
| sockaddr_in : `htons(port)`, `htonl(INADDR_ANY)` | sockaddr_in : `htons(port)`, `inet_pton` | idem serveur UDP | idem client UDP (ou `getaddrinfo`) |
| `bind` (tester !) | (pas de bind) | `bind` + `listen` | `connect` (tester !) |
| `recvfrom` (remplit l'adresse du client) → `sendto` | `sendto` → `recvfrom` | boucle : `accept` → `read`/`write` → `close` | `write` / `read` |

### M6 : lire un message en TCP
Se demander « **comment je sais que le message est fini ?** » :
- taille fixe → `read_full` ;
- délimiteur (`'\n'`, `"\r\n"`, ligne vide) → lire octet par octet ;
- fermeture → lire jusqu'à `read == 0` ;
- taille annoncée → lire l'en-tête, puis exactement N octets.

### M7 : attendre plusieurs sources (tubes, sockets, terminal)
→ **`poll`** : un tableau de `struct pollfd` avec `events = POLLIN`. On teste `revents & (POLLIN | POLLHUP)`. Quand `read == 0`, on ferme le descripteur et on met `fd = -1`.

### M8 : envoyer des données structurées
On ne fait **jamais** `write(s, &ma_struct, sizeof ma_struct)`. On **sérialise** dans un `uint8_t[]` : on fixe l'ordre et la taille de chaque champ, on convertit avec `htonl`/`htons`, et on utilise `memcpy`.

---

## ⚠️ 4. Les pièges

1. **`++x` n'est pas atomique** : toute variable partagée et modifiée doit être protégée par un mutex.
2. **Attente active** (`while (!flag);`) : interdit, on utilise un sémaphore ou `join`.
3. Passer `&i` (compteur de boucle) à plusieurs threads : utiliser un tableau `ids[i]`.
4. Renvoyer depuis un thread l'adresse d'une **variable locale** : faux, il faut allouer sur le tas.
5. `main` qui se termine **sans `join`** : le processus meurt, et tous ses threads avec lui.
6. Oublier de **fermer** les extrémités inutilisées d'un tube : le lecteur ne voit jamais la fin, il y a blocage.
7. Code après un `exec` : seulement en cas d'**erreur** (`perror` + `exit`).
8. `fork` avec un tampon stdio non vide : **affichages en double** (sortie redirigée = fully buffered). `_exit` ou `kill` : affichages **perdus**. Solution : `fflush(stdout)` avant `fork`, ou `setvbuf`.
9. `read` peut renvoyer **moins** que demandé, en particulier sur un tube ou une socket TCP.
10. `write(fd, s, sizeof(s))` sur un `char *` écrit 8 octets (la taille du pointeur) : utiliser `strlen(s)`.
11. Oublier `htons` sur le port, ou `htonl`/`ntohl` sur les entiers envoyés : le programme ne marche qu'entre deux machines de même boutisme.
12. Avec UDP, le serveur **doit** récupérer l'adresse du client (`recvfrom`) pour lui répondre. Avec TCP, on lit et écrit sur la socket renvoyée par **`accept`**, pas sur la socket d'écoute.
13. `poll` : tester **`revents`**, pas `events`.
14. **Deadlock** : prendre plusieurs verrous dans un **ordre différent** selon les threads. Règle : un ordre global.
15. Mutex : `unlock` par **le même thread** que le `lock`. Pour signaler quelque chose à un autre thread, on utilise un sémaphore.
16. `sort f > f` vide f (le shell tronque avant de lancer sort).
17. Les **VLA** sont interdits (`int t[n]`) : utiliser `malloc`.

---

## 📋 5. Les squelettes qui tombent

```c
/* attendre tous les enfants */
while (wait(NULL) != -1) ;

/* N threads + join */
pthread_t th[N];
for (int i = 0; i < N; i++) pthread_create(&th[i], NULL, f, &args[i]);
for (int i = 0; i < N; i++) pthread_join(th[i], NULL);

/* section critique */
pthread_mutex_lock(&m); /* ... */ pthread_mutex_unlock(&m);

/* A avant B */
/* A : */ faire_A(); sem_post(&s);      /* B : */ sem_wait(&s); faire_B();

/* copie de fichier */
while ((n = read(fdin, buf, BUFSZ)) > 0) write(fdout, buf, n);

/* redirection de la sortie standard */
dup2(fd, 1); close(fd);

/* vérifier les arguments */
if (argc != 2) { fprintf(stderr, "Usage: %s ARG\n", argv[0]); exit(EXIT_FAILURE); }
if (sscanf(argv[1], "%d", &n) != 1) { fprintf(stderr, "entier attendu\n"); exit(EXIT_FAILURE); }
```
