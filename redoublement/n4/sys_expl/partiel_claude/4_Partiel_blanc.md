# Système et Réseaux : partiel blanc (3 h, sur papier)

> Même esprit que les partiels 2025 et 2026. Barème sur 60.
> On peut supposer que les appels système réussissent, **sauf** ceux qu'il faut impérativement tester (`open`, `bind`, `connect`…). Les inclusions sont inutiles. Les prototypes sont ceux de la fin des sujets officiels.

---

## Exercice 1 : Processus (8 pts)

```c
int main(void)
{
    for (int i = 0; i < 3; i++) {
        if (fork() == 0) {
            if (i % 2 == 0)
                printf("A%d\n", i);
            else {
                printf("B%d\n", i);
                exit(0);
            }
        }
    }
    while (wait(NULL) != -1)
        ;
    printf("fin\n");
    return 0;
}
```

1. (4 pts) Dessiner l'arbre de création des processus, avec les affichages de chacun.
2. (2 pts) Combien de processus sont créés ? Combien de fois chaque chaîne est-elle affichée ?
3. (2 pts) On lance `./a.out > sortie.txt` après avoir remplacé la ligne `printf("A%d\n", i);` par `printf("A%d ", i);` (sans fin de ligne). Pourquoi certains « A0 » peuvent-ils apparaître plusieurs fois dans le fichier ?

## Exercice 2 : Threads et dépendances (12 pts)

On dispose de fonctions longues et sans effet de bord : `double f1(double)`, `double f2(double)`, `double f3(double, double)` et `double f4(double)`. Le programme séquentiel calcule :

```c
double a = f1(x), b = f2(x);
double res = f3(a, b) + f4(b);
```

1. (2 pts) Dessiner le graphe de dépendances.
2. (10 pts) Paralléliser avec **un seul** thread supplémentaire, **sans variable globale autre qu'un sémaphore**. Le thread supplémentaire calcule b puis f4(b), et **renvoie f4(b) par `pthread_join`** (résultat alloué sur le tas). Le thread initial doit pouvoir calculer f3(a, b) **dès que b est disponible**, sans attendre la fin du calcul de f4. Libérer toute la mémoire.

## Exercice 3 : Synchronisation, le parking (10 pts)

Un parking a `N_PLACES` places. `N_VOITURES` threads « voiture » font en boucle : entrer (s'il y a une place, sinon attendre), stationner (durée quelconque), sortir. Une variable globale `occupees` compte les voitures présentes.

1. (6 pts) Écrire la fonction `void *voiture(void *arg)` et les initialisations dans `main`, avec un sémaphore et un mutex. Une voiture ne doit jamais attendre quand il reste une place, et plusieurs voitures doivent pouvoir stationner **en même temps**.
2. (2 pts) Pourquoi ne pas utiliser seulement le test `if (occupees < N_PLACES)` sans sémaphore ?
3. (2 pts) Qu'est-ce qu'un interblocage ? Donner une règle simple pour les éviter quand un thread doit prendre plusieurs verrous.

## Exercice 4 : Fichiers et tubes (14 pts)

1. (4 pts) Écrire `long compter_lignes(int fd)`, qui compte les `'\n'` du fichier de descripteur fd, en utilisant `read` avec un tampon de 4096 octets.
2. (2 pts) Écrire le début de `main` : il prend exactement un argument (un nom de fichier). Sinon, message d'usage sur la bonne sortie et statut d'échec. Le fichier est ouvert en lecture, avec gestion de l'erreur.
3. (6 pts) Écrire un programme C qui exécute l'équivalent de la commande shell `sort fichier | uniq -c` (deux processus enfants, un tube, des redirections), puis attend la fin des deux enfants.
4. (2 pts) Que se passe-t-il si le parent oublie de fermer `tube[1]` ? Justifier.

## Exercice 5 : Réseau, le protocole SOMME (16 pts)

Le protocole applicatif SOMME fonctionne au-dessus de **TCP**, port **4321** :
- le client envoie un entier k sur **1 octet** non signé, puis k entiers non signés de **4 octets en ordre réseau** ;
- le serveur répond la **somme** sur 4 octets en ordre réseau, puis ferme la connexion.

1. (2 pts) Que signifie TCP ? Citer deux différences avec UDP. Qui met en œuvre TCP ?
2. (2 pts) Pourquoi le protocole doit-il préciser « 4 octets » et « ordre réseau » ? Pourquoi ne pas envoyer directement un `struct { uint8_t k; uint32_t v[3]; }` ?
3. (2 pts) Écrire `ssize_t read_full(int fd, void *buf, size_t n)`, qui lit exactement n octets, sauf si la connexion est fermée avant.
4. (4 pts) Écrire `void traiter_client(int s)`, qui lit une requête sur la socket connectée s et envoie la réponse.
5. (3 pts) Écrire la partie du serveur qui crée la socket d'écoute et sert les clients les uns après les autres, pour toujours.
6. (3 pts) Écrire le client : il se connecte à l'adresse IPv4 donnée en `argv[1]`, envoie la requête pour 10, 20 et 12 en **un seul `write`** (en sérialisant dans un tableau d'octets), puis affiche la réponse.

---
---

# CORRIGÉ (tout le code a été compilé et exécuté)

## Ex. 1 (vérifié)

1. Arbre :
```
P0 ─┬─ C0 (i=0) : « A0 », continue la boucle
    │     ├─ C01 (i=1) : « B1 », exit
    │     └─ C02 (i=2) : « A2 », fin de boucle, « fin »
    │   puis C0 : wait ×2, « fin »
    ├─ C1 (i=1) : « B1 », exit
    └─ C2 (i=2) : « A2 », fin de boucle, « fin »
P0 : wait ×3, « fin »
```
2. **5 processus créés**. Affichages : **A0 ×1, B1 ×2, A2 ×2, fin ×4**.
3. Sans `\n`, et avec la sortie redirigée vers un fichier (*fully buffered*), « A0 » reste dans le **tampon** de C0. Quand C0 fait `fork` aux tours suivants, ses enfants C01 et C02 **héritent d'une copie du tampon**, et chacun l'écrit à sa terminaison. « A0 » apparaît donc 3 fois. Solution : `fflush(stdout)` avant `fork`.

## Ex. 2 (vérifié : même résultat que le calcul séquentiel)

1. Graphe : x → a ; x → b ; (a, b) → f3 ; b → f4 ; (f3, f4) → res.
2. Code :
```c
struct donnees { double x, b; };
sem_t b_pret;                                  /* seule globale autorisée */

void *t2(void *arg) {
    struct donnees *dn = arg;
    dn->b = f2(dn->x);
    sem_post(&b_pret);                         /* b est prêt : le thread initial peut calculer f3 */
    double *d = malloc(sizeof(double));
    *d = f4(dn->b);
    return d;
}

int main(void) {
    struct donnees dn;
    scanf("%lf", &dn.x);
    sem_init(&b_pret, 0, 0);
    pthread_t th;
    pthread_create(&th, NULL, t2, &dn);        /* dn est dans la pile de main, qui fait join : ok */
    double a = f1(dn.x);                       /* en parallèle de f2 */
    sem_wait(&b_pret);
    double c = f3(a, dn.b);                    /* en parallèle de f4 */
    void *r;
    pthread_join(th, &r);
    double res = c + *(double *) r;
    free(r);
    sem_destroy(&b_pret);
    printf("%g\n", res);
    return 0;
}
```
**Pourquoi un sémaphore et pas seulement `join` ?** Un `join` attendrait aussi la fin de f4, alors que f3 n'a besoin que de b.

## Ex. 3 (vérifié : occupation maximale = N_PLACES)

1. Code :
```c
sem_t places;                 /* initialisé à N_PLACES : une « ressource » par place */
pthread_mutex_t m;            /* protège occupees */
int occupees = 0;

void *voiture(void *arg) {
    for (;;) {
        sem_wait(&places);                    /* attend une place libre */
        pthread_mutex_lock(&m); occupees++; pthread_mutex_unlock(&m);
        stationner();                         /* HORS mutex : plusieurs voitures en même temps */
        pthread_mutex_lock(&m); occupees--; pthread_mutex_unlock(&m);
        sem_post(&places);                    /* libère la place */
    }
}
/* main : sem_init(&places, 0, N_PLACES); pthread_mutex_init(&m, NULL);
          create ×N_VOITURES ; join ×N_VOITURES ; destroy */
```
2. Le test puis l'incrément ne sont **pas atomiques** : deux voitures peuvent voir 2 < 3 et entrer toutes les deux (compétition). De plus, une voiture qui trouve le parking plein devrait boucler : c'est de l'**attente active**. Le sémaphore fait les deux choses atomiquement, et **endort** la voiture.
3. C'est une situation où des threads s'attendent mutuellement pour toujours. **Règle** : tous les threads prennent les verrous **dans le même ordre global**.

## Ex. 4

1. Code :
```c
long compter_lignes(int fd) {
    char buf[4096];
    ssize_t n;
    long nb = 0;
    while ((n = read(fd, buf, sizeof(buf))) > 0)
        for (ssize_t i = 0; i < n; i++)          /* seulement les n octets lus ! */
            if (buf[i] == '\n') nb++;
    if (n < 0) perror("read");
    return nb;
}
```
2. Code :
```c
if (argc != 2) { fprintf(stderr, "Usage: %s FICHIER\n", argv[0]); exit(EXIT_FAILURE); }
int fd = open(argv[1], O_RDONLY);
if (fd < 0) { perror(argv[1]); exit(EXIT_FAILURE); }
```
3. Même schéma que `sort foo | sponge foo` (testé) :
```c
int tube[2];
pipe(tube);
if (fork() == 0) {
    close(tube[0]); dup2(tube[1], 1); close(tube[1]);
    execlp("sort", "sort", "fichier", NULL);
    perror("sort"); exit(1);
}
if (fork() == 0) {
    close(tube[1]); dup2(tube[0], 0); close(tube[0]);
    execlp("uniq", "uniq", "-c", NULL);
    perror("uniq"); exit(1);
}
close(tube[0]); close(tube[1]);
while (wait(NULL) != -1) ;
```
4. Le tube garde un **écrivain ouvert** (le parent). Quand sort a fini, `uniq` ne reçoit jamais la fin de fichier (`read` ne renvoie 0 que si **toutes** les extrémités d'écriture sont fermées). Il reste donc bloqué, et le parent aussi, dans `wait` : le programme ne se termine jamais.

## Ex. 5 (protocole testé en local : 10 + 20 + 12 → 42)

1. **Transmission Control Protocol**. C'est un protocole **avec connexion**, qui fournit un **flux d'octets fiable** (réordonné, réémis), sans bords de messages. UDP est **sans connexion**, envoie des **datagrammes** (bords préservés) et ne garantit rien. TCP et UDP sont mis en œuvre par le **système d'exploitation**.
2. Les deux machines peuvent avoir des **tailles d'entiers** et des **boutismes** différents : il faut donc fixer la taille et l'ordre des octets. Une `struct` contient du **padding** (ici 3 octets après k), qui dépend du compilateur, et ses entiers sont dans le boutisme de la machine. Il faut **sérialiser**.
3. Code :
```c
ssize_t read_full(int fd, void *buf, size_t n) {
    size_t tot = 0;
    while (tot < n) {
        ssize_t r = read(fd, (char *) buf + tot, n - tot);
        if (r < 0) return -1;
        if (r == 0) break;
        tot += r;
    }
    return tot;
}
```
4. Code :
```c
void traiter_client(int s) {
    uint8_t k;
    if (read_full(s, &k, 1) != 1) return;
    uint32_t somme = 0;
    for (int i = 0; i < k; i++) {
        uint32_t v;
        if (read_full(s, &v, 4) != 4) return;
        somme += ntohl(v);
    }
    somme = htonl(somme);
    write(s, &somme, 4);
}
```
5. Code :
```c
int sl = socket(AF_INET, SOCK_STREAM, 0);
if (sl < 0) { perror("socket"); exit(1); }
struct sockaddr_in sa = { .sin_family = AF_INET, .sin_port = htons(4321),
                          .sin_addr.s_addr = htonl(INADDR_ANY) };
int opt = 1;
setsockopt(sl, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int));
if (bind(sl, (struct sockaddr *) &sa, sizeof(sa)) < 0) { perror("bind"); exit(2); }
if (listen(sl, 128) < 0) { perror("listen"); exit(2); }
for (;;) {
    int c = accept(sl, NULL, NULL);
    if (c < 0) { perror("accept"); continue; }
    traiter_client(c);
    close(c);                      /* le protocole dit : le serveur ferme */
}
```
6. Code :
```c
int s = socket(AF_INET, SOCK_STREAM, 0);
struct sockaddr_in dst = { .sin_family = AF_INET, .sin_port = htons(4321) };
if (inet_pton(AF_INET, argv[1], &dst.sin_addr) != 1) { fprintf(stderr, "adresse IPv4 invalide\n"); exit(1); }
if (connect(s, (struct sockaddr *) &dst, sizeof(dst)) < 0) { perror("connect"); exit(1); }
uint32_t vals[] = { 10, 20, 12 };
uint8_t msg[1 + 3 * 4];
msg[0] = 3;
for (int i = 0; i < 3; i++) {
    uint32_t v = htonl(vals[i]);
    memcpy(msg + 1 + 4 * i, &v, 4);
}
write(s, msg, sizeof(msg));
uint32_t r;
if (read_full(s, &r, 4) == 4) printf("%" PRIu32 "\n", ntohl(r));
close(s);
```
