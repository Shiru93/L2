# Système et Réseaux : le cours expliqué

> Processus, threads, synchronisation, entrées-sorties, tubes, sockets UDP/TCP, DNS.
> Écrit à partir des CM0 à CM11 de P. Rousselin (2026 ; le CM10 n'est pas dans le dossier), des TD 1 à 10, des TP 0 à 10 et des partiels 2025 et 2026.
> **Tout le code de ce fichier a été compilé (gcc -Wall) et exécuté** ; le code avec threads a aussi été passé à ThreadSanitizer.

---

## 0. Organisation et règles du jeu

- **Note** : NF = max( (EvC + 2·Pa1 + Pr + 4·Pa2) / 8 ; (Pa1 + 2·Pa2) / 3 ). EvC = QCM en TD/TP, Pr = projet (Freescord en 2026).
- **Rattrapage** : max( Pa ; (EvC + Pr + 6·Pa) / 8 ).
- Partiels de **3 h**, sur papier. Les **prototypes des appels système sont fournis en fin d'énoncé** : inutile de les apprendre par cœur, mais il faut savoir **s'en servir**.
- Compilation : `gcc -Wall -Wvla -std=c99 -g` (+ `-pthread` pour les threads). Les **VLA sont interdits** (`int tab[n]` avec n non constant).
- **valgrind** pour les fuites mémoire et les accès hors limites.
- Toujours **tester la valeur de retour** d'un appel système (en général −1 = erreur), puis `perror("nom_appel")` et `exit(code > 0)`.

---

## 1. Rappels utiles sur les entiers (CM0, TD8)

- 1 octet = 8 bits, soit 256 valeurs. `char` fait **toujours** 1 octet ; sa signitude dépend de la machine.
- Un type signé sur n octets va de −2^(8n−1) à 2^(8n−1) − 1 (**complément à 2** : 11111111 vaut −1).
- `size_t` : type non signé des tailles (résultat de `sizeof`), affiché avec `%zu`. `ssize_t` : sa version signée (retour de `read` et `write`, pour pouvoir valoir −1).
- Types de taille fixe (`<stdint.h>`) : `int8_t`, `uint16_t`, `uint32_t`… Pour les afficher (`<inttypes.h>`) : `printf("%" PRIu32, n)` ; pour les lire : `scanf("%" SCNu32, &n)`.
- **Boutisme (endianness)** : l'ordre des octets d'un entier en mémoire.
  - **petit-boutiste** (x86) : l'octet de poids **faible** en premier. 2026 = 0x07ea est stocké `ea 07`.
  - **gros-boutiste** : l'octet de poids **fort** en premier (`07 ea`). C'est l'**ordre réseau** (*network byte order*).
- Conversions : `htons`/`ntohs` (16 bits, pour les ports) et `htonl`/`ntohl` (32 bits). h = host, n = network.

**Opérations bit à bit (TD8)** : `&` (et), `|` (ou), `^` (ou exclusif), `~` (non), `<<` et `>>` (décalages). Extraire l'octet numéro k (depuis le poids faible) : `(x >> (8 * k)) & 0xff`.

```c
/* htonl « à la main » : on range l'octet de poids fort en premier en mémoire */
uint32_t mon_htonl(uint32_t x) {
    uint8_t octets[4] = { (x >> 24) & 0xff, (x >> 16) & 0xff, (x >> 8) & 0xff, x & 0xff };
    uint32_t res;
    memcpy(&res, octets, 4);
    return res;
}
```

---

## 2. Noyau, appels système, processus (CM1)

- Le **noyau** gère les autres programmes (ordonnancement, mémoire) et a le **monopole du matériel**.
- Un **appel système** fait passer le processeur en **mode privilégié**, saute dans le code du noyau, qui vérifie les droits, rend le service (ou endort le processus en attendant la ressource), puis revient en mode utilisateur.
  - `man 2 xxx` : les appels système (`fork`, `read`…) ; `man 3 xxx` : les fonctions de bibliothèque (`printf`, `execlp`…).
  - `strace ./prog` affiche les appels système d'un processus.
- **Programme** = fichier exécutable, inerte. **Processus** = instance en cours d'exécution d'un programme. Il a un **PID** (> 0), un parent (**PPID**), sa **propre mémoire** et un état :
  - **R** : en cours d'exécution, ou prêt dans la file ;
  - **S** : endormi, en attente d'un événement ;
  - **T** : stoppé par un signal ;
  - **Z** : **zombie**, mort mais pas encore attendu par son parent.
- **Ordonnancement en tourniquet (round-robin)** : le processus en tête de file s'exécute pendant un court quantum de temps, puis retourne en fin de file s'il n'a pas fini.
- Le processus de PID 1 (`systemd` ou `init`) est l'ancêtre de tous les autres.

---

## 3. fork, exit, wait, exec, signaux (CM1, CM2, TD1, TD2, TP1, TP2)

### 3.1 fork

```c
pid_t fork(void);
```

`fork` crée une **copie quasi identique** du processus appelant. Les deux processus continuent **après le fork**, chacun de son côté, et ne diffèrent que par la valeur de retour :
- **0** dans l'**enfant** ;
- le **PID de l'enfant** (> 0) dans le **parent** ;
- **−1** en cas d'échec (table des processus pleine…).

```c
pid_t p;
switch (p = fork()) {
case -1: perror("fork"); exit(1);
case 0:  /* code de l'enfant */ break;
default: /* code du parent, p = PID de l'enfant */
}
```

> ⚠️ **La mémoire est COPIÉE, pas partagée** : une variable modifiée dans l'enfant ne change pas dans le parent.

> ⚠️ **Les tampons de stdio sont copiés aussi !** Si `printf("plop\n")` est encore dans le tampon au moment du `fork` (sortie redirigée vers un fichier ou un tube, donc *fully buffered*), il sera écrit **deux fois**. C'est le bonus du TD1 : `./a.out 2 | grep plop | wc -l` donne 5 au lieu de 3.

### 3.2 Fin d'un processus et statut de sortie

- `return n;` depuis `main`, ou `exit(n);` de n'importe où. On utilise 0 pour un succès et une valeur > 0 pour une erreur (`EXIT_SUCCESS`, `EXIT_FAILURE`).
- `exit` **vide les tampons de stdio** ; `_exit` ne le fait **pas** (des `printf` peuvent alors être perdus).
- `errno` : variable globale (une par thread) remplie quand un appel échoue. `perror("msg")` affiche « msg: Explication » sur stderr ; `strerror(errno)` donne la chaîne.

### 3.3 wait

```c
pid_t wait(int *wstatus);   /* NULL si on ne veut pas le statut */
```

- **Bloquant** : endort le parent jusqu'à la mort d'un enfant. Si un enfant est déjà mort, retourne tout de suite.
- Retourne le PID de l'enfant mort, ou **−1 s'il n'y a plus d'enfant**. D'où l'idiome :
```c
while (wait(NULL) != -1) ;          /* attendre tous les enfants */
```
- Lire le statut :
```c
int st;
wait(&st);
if (WIFEXITED(st))   printf("statut %d\n", WEXITSTATUS(st));
else if (WIFSIGNALED(st)) printf("tué par le signal %d\n", WTERMSIG(st));
```
- **Zombie** : un enfant mort dont le parent est vivant mais ne l'a pas encore `wait`. Il ne consomme plus de ressources, mais reste dans la table des processus. Si le parent meurt, ses enfants sont adoptés par le processus 1, qui les attend.

### 3.4 exec

`exec` **remplace** le programme du processus courant (code, pile, tas, données) par un autre. **Le PID ne change pas.** **`exec` ne retourne qu'en cas d'échec**, donc le code qui le suit n'est exécuté que s'il y a une erreur.

| Fonction | Arguments | Cherche dans le PATH ? |
|---|---|---|
| `execl(chemin, arg0, arg1, …, NULL)` | liste | non |
| `execlp(fichier, arg0, arg1, …, NULL)` | liste | **oui** (si pas de `/`) |
| `execv(chemin, argv)` | tableau terminé par NULL | non |
| `execvp(fichier, argv)` | tableau | **oui** |

Moyen mnémotechnique : **l** = list, **v** = vector, **p** = PATH, **e** = environnement.

```c
if (fork() == 0) {
    execlp("ls", "ls", "-l", "/usr", NULL);   /* arg0 = nom du programme, liste terminée par NULL */
    perror("execlp");                         /* atteint seulement si exec a échoué */
    exit(1);
}
wait(NULL);
```

On peut `exec` un binaire compilé, ou un script qui commence par `#!/chemin/interpreteur`.

### 3.5 Signaux

- Une forme rudimentaire de communication entre processus. `kill -l` liste les signaux.
- Envoyer un signal : `int kill(pid_t pid, int sig);`. Avec pid > 0, on vise un processus ; avec 0, son groupe ; avec −1, tous les processus qu'on a le droit de viser.
- Actions par défaut :
  - **tuer** : `SIGTERM`, `SIGINT` (Ctrl-C), `SIGKILL` (impossible à intercepter), `SIGSEGV` (accès mémoire interdit), `SIGPIPE` (écriture dans un tube sans lecteur) ;
  - **stopper** : `SIGTSTP` (Ctrl-Z), `SIGSTOP` ;
  - **reprendre** : `SIGCONT` ;
  - **ignorer** : `SIGCHLD` (envoyé au parent à la mort d'un enfant).

### 3.6 Méthode pour les exercices « arbre des processus »

1. Dessiner le processus initial P0.
2. Suivre le code **ligne par ligne, pour chaque processus** : à chaque `fork`, ajouter un enfant. **L'enfant reprend juste après le fork**, avec les **mêmes valeurs des variables** (et le même compteur de boucle !).
3. Noter à côté de chaque processus ce qu'il affiche et comment il meurt (`return`, `exit`, `kill`, ou `exec` qui le transforme).
4. Pour les questions « en fonction de n » : écrire une **récurrence** (par exemple u(n, p) = n·(1 + u(n, p − 1))), puis la résoudre.

Les résultats vérifiés sont dans les exercices corrigés (TD1, TD2, partiel 2026).

---

## 4. Threads (CM3, TD3, TP3)

### 4.1 Pointeurs génériques et pointeurs de fonctions

- `void *` : une adresse « sans type ». On peut y mettre n'importe quelle adresse, et la mettre dans n'importe quel pointeur, **sans cast**. On ne peut **ni la déréférencer, ni faire d'arithmétique** dessus (on ne connaît pas la taille de l'objet pointé).
- Le type « pointeur vers une fonction qui prend un `void *` et renvoie un `void *` » s'écrit `void *(*)(void *)`.

### 4.2 Créer et attendre un thread

```c
#include <pthread.h>
int pthread_create(pthread_t *th, NULL, void *(*start_routine)(void *), void *arg);
int pthread_join(pthread_t th, void **retval);     /* retval = NULL si on ne veut pas le résultat */
```

- Le nouveau thread exécute `start_routine(arg)`. Il se termine quand cette fonction **retourne**.
- `pthread_create` renvoie **0 en cas de succès** (et non −1 en cas d'erreur !), d'où le test `!= 0`.
- Compiler avec **`-pthread`**.
- Analogie : `fork` ↔ `pthread_create`, `wait` ↔ `pthread_join`.

> 🔑 **Différence fondamentale : les threads d'un même processus PARTAGENT la mémoire** (variables globales, tas, et même la pile des autres si on leur passe une adresse). Les processus, eux, ont chacun leur copie.

### 4.3 Passer des données à un thread et récupérer un résultat

```c
struct worker_arg { int from; int n; double *results; };

void *worker(void *arg) {
    struct worker_arg *wa = arg;              /* pas besoin de cast depuis void * */
    for (int i = wa->from; i < wa->n; i += NUM_THREADS)
        wa->results[i] = compute(i);
    free(wa);                                 /* chaque thread libère SA structure */
    return NULL;
}

/* dans main : */
pthread_t th[NUM_THREADS];
for (int i = 0; i < NUM_THREADS; i++) {
    struct worker_arg *wa = malloc(sizeof(*wa));   /* une structure PAR thread, sur le tas */
    wa->from = i; wa->n = n; wa->results = results;
    pthread_create(&th[i], NULL, worker, wa);
}
for (int i = 0; i < NUM_THREADS; i++)
    pthread_join(th[i], NULL);
```

**Renvoyer un résultat** : on l'alloue sur le tas, puis on le récupère avec `pthread_join`.
```c
void *f(void *arg) {
    int *tab = arg;
    int *res = malloc(sizeof(int));
    *res = tab[0] + tab[1];
    return res;                              /* JAMAIS l'adresse d'une variable locale ! */
}
void *r;
pthread_join(t, &r);
printf("%d\n", *(int *) r);
free(r);
```

> ⚠️ **Piège classique (TP)** : `pthread_create(&th[i], NULL, f, &i);` dans une boucle. Tous les threads reçoivent **la même adresse** `&i`, et i a souvent déjà changé quand le thread la lit. Solution : un tableau `int ids[N]` avec `ids[i] = i`, puis passer `&ids[i]`. C'est la « promotion d'un scalaire en vecteur ».

---

## 5. Compétition et synchronisation (CM4, CM5, TD4, TD5, TP4, TP5)

### 5.1 Le vocabulaire

- **Indéterminisme** : le résultat ne dépend pas seulement de l'entrée (il dépend de l'ordonnancement).
- **Situation de compétition (race condition)** : le résultat dépend de l'ordre, arbitraire, dans lequel les threads (ou les processus) font leurs actions. Il y a compétition entre threads dès que **plusieurs accèdent à la même case mémoire et qu'au moins un écrit**.
- **Atomicité** : `++x` n'est **pas** atomique. C'est en réalité 3 instructions (charger dans un registre, incrémenter, réécrire). Si deux threads s'entrelacent, on perd des incréments : `million.c` donne 997592 au lieu de 1000000.
- **Attente active** (`while (!fini) ;`) : à **proscrire**, car elle consomme le processeur pour rien. On utilise des **appels bloquants**, qui endorment le thread : `join`, `sem_wait`, `mutex_lock`, `read`, `wait`…
- **Section critique** : portion de code où un seul thread à la fois doit accéder à une ressource. Elle doit être **la plus courte possible**.
- **Interblocage (deadlock)** : des threads s'attendent mutuellement, pour toujours.
- **Famine (starvation)** : un thread peut attendre indéfiniment, alors que les autres avancent.

### 5.2 Mutex : protéger une section critique

```c
pthread_mutex_t m;
pthread_mutex_init(&m, NULL);
pthread_mutex_lock(&m);      /* bloque si un autre thread tient le verrou */
++compteur;                  /* section critique */
pthread_mutex_unlock(&m);    /* doit être fait par le MÊME thread que le lock */
pthread_mutex_destroy(&m);
```

### 5.3 Sémaphores : compter des ressources ou signaler une condition

Un sémaphore est un compteur ≥ 0, qu'on ne lit jamais directement.

```c
#include <semaphore.h>
sem_t s;
sem_init(&s, 0, valeur_initiale);   /* 2e argument toujours 0 dans ce cours */
sem_wait(&s);    /* si compteur == 0 : dort ; sinon décrémente. ATOMIQUE */
sem_post(&s);    /* incrémente et réveille UN thread en attente */
sem_destroy(&s);
```

**Choisir la valeur initiale (c'est crucial)** :
- **1** : verrou ouvert (exclusion mutuelle ; un mutex est alors plus clair) ;
- **0** : « l'événement n'a pas encore eu lieu » (attendre qu'une tâche soit finie) ;
- **N** : N ressources disponibles (N places dans un entrepôt).

**Mutex ou sémaphore ?** Un mutex sert aux **sections critiques** (verrouillé et déverrouillé par le même thread). Un sémaphore sert à **attendre ou signaler** une ressource ou une condition. Un thread fait `post`, un **autre** fait `wait`.

### 5.4 Le schéma « A avant B » et les graphes de dépendances (TD4, P1 et P2 2026)

```c
sem_t a_fini;                    /* initialisé à 0 */
/* thread A : */ faire_A(); sem_post(&a_fini);
/* thread B : */ preparer_B(); sem_wait(&a_fini); faire_B();
```

**Méthode pour paralléliser un calcul avec des dépendances** :
1. **Dessiner le graphe** : une flèche X → Y si Y utilise le résultat de X.
2. Les calculs indépendants vont dans des threads différents. On évite de créer un thread pour ce que le thread courant peut faire lui-même.
3. Pour chaque flèche entre deux threads différents : un **sémaphore initialisé à 0** (post après X, wait avant Y). Si le résultat est consommé par **k** tâches, on fait **k** `post` (ou k sémaphores).
4. Si X a été calculé par un thread qui se termine juste après, un simple **`pthread_join`** suffit.
5. Protéger les **affichages** concurrents par un **mutex**.

### 5.5 Les grands problèmes classiques (Dijkstra)

**Producteurs / consommateurs** (entrepôt de N places) :
```c
sem_t places, produits;                 /* places = N, produits = 0 */
pthread_mutex_t m;                      /* accès à la pile ou à la file */
/* producteur */ x = produire(); sem_wait(&places);   lock(m); deposer(x); unlock(m); sem_post(&produits);
/* consommateur */                sem_wait(&produits); lock(m); x = prendre(); unlock(m); sem_post(&places); utiliser(x);
```
> Le producteur **consomme une place** et **produit un produit**, et inversement pour le consommateur. Ne jamais faire `sem_wait` **en tenant le mutex** si l'autre côté a besoin du mutex pour faire le `post`, sinon c'est un deadlock.

**Dîner des philosophes** : si chacun prend sa fourchette gauche puis sa droite, on obtient un **deadlock circulaire** (tous tiennent leur fourchette gauche). Solution simple : **toujours prendre les fourchettes dans un ordre global** (la plus petite d'abord). Le philosophe 4 prend alors la 0 avant la 4, ce qui casse le cycle (vérifié : 5 × 100000 repas, sans blocage).

> 🔑 **Règle anti-deadlock** : si plusieurs verrous sont nécessaires, tous les threads les prennent **dans le même ordre**.

**Lecteurs / écrivains** :
```c
int nb_lecteurs = 0; pthread_mutex_t m; sem_t bib_vide;   /* bib_vide = 1 */
/* écrivain */ sem_wait(&bib_vide); ecrire(); sem_post(&bib_vide);
/* lecteur */
lock(m); if (nb_lecteurs == 0) sem_wait(&bib_vide); nb_lecteurs++; unlock(m);   /* le 1er allume */
lire();
lock(m); nb_lecteurs--; if (nb_lecteurs == 0) sem_post(&bib_vide); unlock(m);   /* le dernier éteint */
```
Cette solution donne la **priorité aux lecteurs**, d'où un risque de **famine des écrivains**. Correction : un sémaphore `tourniquet` (= 1). L'écrivain le **ferme** (`wait`) avant d'attendre `bib_vide` et ne le rouvre qu'après avoir écrit ; chaque lecteur fait `wait(tourniquet); post(tourniquet);` en entrant. Une fois qu'un écrivain attend, aucun **nouveau** lecteur n'entre (vérifié).

---

## 6. Entrées-sorties (CM6, CM7, TD6, TP0, TP6)

### 6.1 Bas niveau (Unix) : descripteurs de fichiers

Le noyau tient pour chaque processus une **table des fichiers ouverts**. Un **descripteur** est un petit entier, indice dans cette table. 0 = entrée standard, 1 = sortie standard, 2 = sortie d'erreur.

```c
#include <fcntl.h>
int fd = open("f", O_RDONLY);                                   /* lecture */
int fd = open("f", O_WRONLY | O_CREAT | O_TRUNC, 0644);         /* écriture, créer, vider */
int fd = open("f", O_WRONLY | O_CREAT | O_APPEND, 0644);        /* ajouter à la fin */
if (fd < 0) { perror("open"); exit(1); }                        /* TOUJOURS tester */
```

- `O_CREAT` : créer le fichier s'il n'existe pas (le 3ᵉ argument donne alors les **permissions**) ; `O_TRUNC` : le vider s'il existe ; `O_EXCL` (avec `O_CREAT`) : échouer s'il existe déjà.
- **Permissions en octal** : r = 4, w = 2, x = 1, pour le propriétaire, le groupe et les autres. `0644` = rw-r--r-- et `0755` = rwxr-xr-x. On **enlève toujours l'`umask`** : avec un umask de 022, 0666 donne 0644.

```c
ssize_t read(int fd, void *buf, size_t count);
ssize_t write(int fd, const void *buf, size_t count);
int close(int fd);
```

- `read` renvoie le nombre d'octets **effectivement** lus, qui peut être **< count**. **0 = fin de fichier**, −1 = erreur.
- `read` est **bloquant** sur le terminal, un tube ou une socket s'il n'y a rien à lire.
- `write` peut écrire **moins** que demandé : pour être rigoureux, on boucle.
- `read` et `write` manipulent des **octets bruts** : le `'\0'` d'une chaîne n'a rien de spécial (on écrit `strlen(s)` octets, pas plus).

**La boucle de copie à connaître par cœur** (`mon_cat`, `mon_cp`, `dcopy` du P2 2026) :
```c
#define BUFSZ 4096
void dcopy(int fdin, int fdout) {
    char buf[BUFSZ];
    ssize_t n;
    while ((n = read(fdin, buf, BUFSZ)) > 0) {
        ssize_t ecrits = 0;
        while (ecrits < n) {
            ssize_t w = write(fdout, buf + ecrits, n - ecrits);
            if (w < 0) { perror("write"); exit(EXIT_FAILURE); }
            ecrits += w;
        }
    }
    if (n < 0) { perror("read"); exit(EXIT_FAILURE); }
}
```

### 6.2 Haut niveau : stdio.h et bufferisation

- `FILE *` contient un descripteur **et un tampon**, ce qui fait moins d'appels système. Flux déjà ouverts : `stdin`, `stdout`, `stderr`.
- `fopen(chemin, "r" | "w" | "a")` correspond à `O_RDONLY`, `O_WRONLY|O_CREAT|O_TRUNC`, `O_WRONLY|O_CREAT|O_APPEND`. Il renvoie NULL en cas d'échec. On ferme avec `fclose`, qui **vide le tampon**.
- Lecture et écriture : `fgetc`/`getchar` renvoient un **`int`** (pour pouvoir valoir `EOF` = −1), `ungetc` remet un caractère dans le flux, `fgets(s, taille, f)` lit une ligne (en gardant le `'\n'`), `fputs`, `fprintf`, `fscanf`, `fread`, `fwrite`.
- **3 modes de bufferisation** :
  - **fully buffered** : par défaut pour les fichiers ordinaires, et pour stdout redirigé vers un fichier ou un tube ;
  - **line buffered** : stdout **sur le terminal** (vidé à chaque `'\n'`) ;
  - **unbuffered** : stderr.
- Contrôle : `fflush(f)` force l'écriture ; `setvbuf(f, NULL, _IOLBF, 0)` passe en mode ligne.

> ⚠️ **Conséquences pratiques** : (1) un `fork` copie le tampon, d'où des affichages en double ; (2) `_exit` ou un `kill` perdent ce qui reste dans le tampon ; (3) sur un tube, le lecteur ne reçoit rien tant que le tampon de l'écrivain n'est pas plein (d'où `stdbuf -oL` ou `setvbuf`).

---

## 7. Tubes et redirections (CM7, TD7, TP7)

### 7.1 Tube anonyme

Un tube est un **fichier FIFO unidirectionnel**, pour communiquer entre processus d'une même machine.

```c
int tube[2];
if (pipe(tube) < 0) { perror("pipe"); exit(1); }
/* tube[0] : extrémité de LECTURE (comme l'entrée standard 0)
   tube[1] : extrémité d'ÉCRITURE (comme la sortie standard 1) */
```

**Les 4 règles d'or** :
1. Créer le tube **avant** le `fork` (pour que les deux processus héritent des descripteurs).
2. Chaque processus **ferme l'extrémité qu'il n'utilise pas**.
3. Quand l'écrivain a fini, il **ferme** `tube[1]`. Le lecteur obtient alors `read == 0` (fin de fichier) **seulement quand TOUS les descripteurs d'écriture sont fermés** (y compris ceux du parent !). Sinon, le lecteur reste bloqué pour toujours.
4. Écrire dans un tube **sans lecteur** envoie `SIGPIPE`, qui tue le processus.

- La lecture est **bloquante** et ne respecte **pas** les « bords » des messages (plusieurs `write` peuvent arriver en un seul `read`). On échange donc souvent des **lignes**.
- Un `write` de taille ≤ `PIPE_BUF` (au moins 512 octets, 4096 sous Linux) est **atomique**.
- **Tube nommé** : `mkfifo("nom", 0644)`. Il apparaît dans l'arborescence avec le type `p`. **`open` est bloquant** tant que l'autre extrémité n'est pas ouverte.

### 7.2 Redirections : dup et dup2

```c
int dup2(int oldfd, int newfd);   /* newfd désigne désormais le même fichier que oldfd */
```

`dup2(fd, 1)` redirige la sortie standard vers fd. Ensuite `printf`, `puts` **et les programmes lancés par `exec`** écrivent dans fd.

**Le schéma `cmd1 | cmd2` (à savoir écrire les yeux fermés)** :
```c
int tube[2];
pipe(tube);
if (fork() == 0) {                       /* cmd1 écrit dans le tube */
    close(tube[0]);
    dup2(tube[1], 1); close(tube[1]);
    execlp("sort", "sort", "foo", NULL);
    perror("execlp"); exit(1);
}
if (fork() == 0) {                       /* cmd2 lit dans le tube */
    close(tube[1]);
    dup2(tube[0], 0); close(tube[0]);
    execlp("sponge", "sponge", "foo", NULL);
    perror("execlp"); exit(1);
}
close(tube[0]); close(tube[1]);          /* LE PARENT FERME TOUT, sinon cmd2 ne voit jamais la fin */
while (wait(NULL) != -1) ;
```

> 💡 `sort foo >foo` **vide** le fichier : le shell ouvre `foo` avec `O_TRUNC` **avant** de lancer sort (vérifié : le fichier est vide). C'est pour cela que `sponge` (P2 2026) lit **toute** son entrée avant d'ouvrir le fichier cible.

---

## 8. Réseau : couches, ports, UDP (CM8, TP8, TP9)

### 8.1 Les couches

| Couche | Rôle | Unité | Exemples |
|---|---|---|---|
| Physique | transmettre des bits | bit | câble, Wi-Fi |
| Liaison | entre voisins d'un même réseau local | **trame** | Ethernet (adresses MAC sur 6 octets) |
| Réseau | acheminer d'une machine à une autre, **sans garantie** d'ordre ni d'arrivée | **paquet** | IPv4 (4 octets), IPv6 (16 octets) |
| Transport | faire communiquer des **processus** | segment / datagramme | **UDP**, **TCP** (mis en œuvre par le **système d'exploitation**) |
| Application | le « langage » de l'application | message | HTTP, DNS, SSH… (**protocole applicatif**) |

Encapsulation : [en-tête Ethernet [en-tête IP [en-tête UDP/TCP [données applicatives]]] CRC].

### 8.2 Numéro de port

- Un **entier non signé sur 16 bits** (0 à 65535), stocké en **gros-boutiste** dans les en-têtes (d'où `htons`). Il identifie le **processus** destinataire sur la machine.
- Les ports **0 à 1023** sont les *well-known ports* : 22 ssh, 53 dns, 80 http, 443 https. Seul root peut les utiliser.
- Le serveur a un port **fixe et connu**. Le client reçoit un **port éphémère**, choisi par le système.
- Outils : `ss` (sockets ouvertes), `/etc/services`, `nmap`, `socat`.

### 8.3 UDP et TCP

| UDP (User Datagram Protocol) | TCP (Transmission Control Protocol) |
|---|---|
| **sans connexion** | connexion (3 poignées de main), fermeture (4) |
| **datagrammes** : chaque message a un début et une fin (**bords préservés**) | **flux d'octets** : aucun lien entre les `write` d'un côté et les `read` de l'autre |
| **aucune garantie** (perte, désordre) ; juste une somme de contrôle | **fiable** : réordonne, réémet les segments perdus (numéros seq/ack, timeout RTO, fenêtre glissante) |
| en-tête de 8 octets ; en pratique ≤ 1472 octets de données | en-tête de 20 à 60 octets, lourd |
| DNS, jeux, streaming | HTTP, SSH, mail |

### 8.4 Protocole applicatif

Il doit fixer : le **protocole transport** et le **port** du serveur, le **format exact des données** (taille et signitude des entiers, boutisme, encodage du texte, fins de ligne), et **qui parle quand**.
Exemple **INCP** : port 1234, le client envoie un entier non signé de **4 octets en ordre réseau**, le serveur répond avec cet entier + 1.

### 8.5 Sockets UDP (code vérifié en local)

```c
/* SERVEUR */
int sock = socket(AF_INET, SOCK_DGRAM, 0);                 /* AF_INET = IPv4, SOCK_DGRAM = UDP */
struct sockaddr_in sa = { .sin_family = AF_INET,
                          .sin_port = htons(1234),           /* port en ordre réseau ! */
                          .sin_addr.s_addr = htonl(INADDR_ANY) };  /* toutes les interfaces */
if (bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0) { perror("bind"); exit(3); }
struct sockaddr_in clt; socklen_t sl = sizeof(clt);         /* sl : paramètre en lecture ET écriture */
uint32_t n;
recvfrom(sock, &n, 4, 0, (struct sockaddr *) &clt, &sl);    /* bloquant ; remplit l'adresse du client */
n = htonl(ntohl(n) + 1);
sendto(sock, &n, 4, 0, (struct sockaddr *) &clt, sl);        /* répondre à l'expéditeur */

/* CLIENT : pas de bind (port éphémère) */
int s = socket(AF_INET, SOCK_DGRAM, 0);
struct sockaddr_in dst = { .sin_family = AF_INET, .sin_port = htons(1234) };
if (inet_pton(AF_INET, argv[1], &dst.sin_addr) != 1) { fprintf(stderr, "adresse invalide\n"); exit(1); }
uint32_t k = htonl(41);
sendto(s, &k, 4, 0, (struct sockaddr *) &dst, sizeof(dst));
```

- `struct sockaddr` est « abstraite » : on remplit une `sockaddr_in` (IPv4) ou une `sockaddr_in6` (IPv6), puis on **caste** en `(struct sockaddr *)`.
- `inet_pton(AF_INET, "127.0.0.1", &addr)` : convertit le texte en binaire (déjà en ordre réseau). `inet_ntop` fait l'inverse.
- `setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(int))` : réutiliser le port sans attendre. **Tester `bind`** (« Address already in use »).

---

## 9. Sérialisation, TCP, poll (CM9, TD9, TD10, TP10)

### 9.1 Alignement et remplissage

Le compilateur aligne les données (un `int` sur une adresse multiple de 4, un `double` ou un pointeur sur un multiple de 8…). Il ajoute donc des **octets de remplissage (padding)**. Exemple : `struct { uint32_t n; char c; uint32_t m; }` fait **12 octets** et non 9 (vérifié).

> ⚠️ **On n'envoie JAMAIS une `struct` telle quelle sur le réseau** : le padding, le boutisme et l'ordre des champs dépendent de la machine et du compilateur.

### 9.2 Sérialiser et désérialiser

On décide, dans le protocole, de l'**ordre** et de la **taille** de chaque champ, et on convertit vers et depuis un tableau d'octets :

```c
void htonfoo(const struct foo *src, uint8_t *dest) {   /* 9 octets : n, m, c */
    uint32_t n = htonl(src->n), m = htonl(src->m);
    memcpy(dest, &n, 4);
    memcpy(dest + 4, &m, 4);
    dest[8] = src->c;
}
void ntohfoo(const uint8_t *src, struct foo *dest) {
    uint32_t n, m;
    memcpy(&n, src, 4); memcpy(&m, src + 4, 4);
    dest->n = ntohl(n); dest->m = ntohl(m); dest->c = src[8];
}
```

### 9.3 Sockets TCP (code vérifié en local)

```c
/* SERVEUR : une socket d'ÉCOUTE + une socket PAR CLIENT */
int sl = socket(AF_INET, SOCK_STREAM, 0);                 /* SOCK_STREAM = TCP */
/* sockaddr_in sa avec INADDR_ANY et htons(port), SO_REUSEADDR ... */
if (bind(sl, (struct sockaddr *) &sa, sizeof(sa)) < 0) { perror("bind"); exit(2); }
if (listen(sl, 128) < 0) { perror("listen"); exit(2); }
for (;;) {
    int c = accept(sl, NULL, NULL);      /* bloquant ; renvoie une NOUVELLE socket connectée au client */
    /* read / write sur c, puis close(c) (ou un thread par client) */
}

/* CLIENT */
int s = socket(AF_INET, SOCK_STREAM, 0);
/* sockaddr_in dst avec inet_pton + htons(port) */
if (connect(s, (struct sockaddr *) &dst, sizeof(dst)) < 0) { perror("connect"); exit(3); }
write(s, &k, 4);
```

- Avec TCP, on utilise `read` et `write` (ou `recv` et `send`), **sans** préciser d'adresse : la socket est déjà connectée.
- `close(s)` envoie un FIN. **De l'autre côté, `read` renvoie 0.**

### 9.4 LE problème de TCP : quand arrêter de lire ?

TCP est un **flux** : un `read(s, buf, 256)` peut renvoyer 1 octet, ou 256, ou un morceau de deux messages. **Seul le protocole applicatif** permet de savoir quand un message est complet. Il y a 4 stratégies :

1. **Taille fixe** connue d'avance (INCP : 4 octets). On boucle jusqu'à avoir tout lu :
```c
ssize_t read_full(int fd, void *buf, size_t n) {
    size_t tot = 0;
    while (tot < n) {
        ssize_t r = read(fd, (char *) buf + tot, n - tot);
        if (r < 0) return -1;
        if (r == 0) break;                /* l'autre côté a fermé */
        tot += r;
    }
    return tot;
}
```
2. **Fermeture de la connexion** à la fin du message : on lit jusqu'à `read == 0` (HTTP `Connection: close`).
3. **Délimiteur** : une fin de ligne (`'\n'` ou `"\r\n"` en HTTP), une ligne vide… On lit alors octet par octet, ou on garde un tampon.
4. **Taille annoncée** au début (`Content-Length: 218`, ou la taille de chaque morceau en hexadécimal pour `Transfer-Encoding: chunked`).

### 9.5 poll : attendre sur plusieurs descripteurs à la fois

**Problème** : lire **alternativement** dans deux tubes (ou sur 4 sockets de joueurs) avec `read` bloque sur le premier, alors que l'autre a peut-être déjà des données.

```c
#include <poll.h>
struct pollfd fds[2] = { { .fd = f1, .events = POLLIN },
                         { .fd = f2, .events = POLLIN } };
int ouverts = 2;
while (ouverts > 0 && poll(fds, 2, -1) > 0) {          /* -1 : attendre indéfiniment */
    for (int i = 0; i < 2; i++) {
        if (fds[i].fd >= 0 && (fds[i].revents & (POLLIN | POLLHUP))) {
            ssize_t r = read(fds[i].fd, buf, sizeof(buf));
            if (r == 0) { close(fds[i].fd); fds[i].fd = -1; ouverts--; }   /* fd < 0 : ignoré par poll */
            else traiter(buf, r);
        }
    }
}
```

- On teste **`revents`** (ce qui s'est passé), et non `events` (ce qu'on attend).
- On teste **`POLLIN | POLLHUP`** : sous Linux, une fin de fichier peut arriver avec seulement POLLHUP.
- `poll` renvoie le nombre de descripteurs prêts, 0 si le délai a expiré, −1 en cas d'erreur.

---

## 10. DNS, IPv6, getaddrinfo (CM11)

- Le **DNS (Domain Name System)** associe des **noms de domaine** à des **adresses IP**. Il fonctionne principalement sur **UDP, port 53**.
- C'est une hiérarchie **décentralisée** : les **serveurs racine** délèguent aux serveurs du TLD (`fr`), qui délèguent à ceux de `univ-paris13.fr`, etc. Il remplace l'ancien fichier centralisé HOSTS.TXT.
- En pratique, le processus demande au **résolveur du système** (qui consulte d'abord `/etc/hosts`), lequel interroge des serveurs **récursifs** (ceux du FAI) qui **mettent en cache**.
- Enregistrements : `A` (IPv4), `AAAA` (IPv6), `NS` (serveur faisant autorité), `CNAME` (alias). Outil : `dig`.
- **IPv6** : 128 bits, écrits en 8 groupes de 4 chiffres hexadécimaux séparés par `:`. Les zéros en tête d'un groupe peuvent être omis, et **une seule** suite de groupes nuls peut être remplacée par `::`. `::1` = loopback, `fe80::/10` = lien local.

```c
#include <netdb.h>
int create_connected_sock(const char *name, const char *service) {
    struct addrinfo hints = { .ai_socktype = SOCK_STREAM }, *res, *it;
    int stat = getaddrinfo(name, service, &hints, &res);     /* name : "www.x.fr" ou "127.0.0.1" ; service : "80" ou "http" */
    if (stat != 0) { fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(stat)); return -1; }
    int sock = -1;
    for (it = res; it != NULL; it = it->ai_next) {           /* liste chaînée : on essaie chaque adresse */
        sock = socket(it->ai_family, it->ai_socktype, it->ai_protocol);
        if (sock < 0) continue;
        if (connect(sock, it->ai_addr, it->ai_addrlen) == 0) break;
        close(sock); sock = -1;
    }
    freeaddrinfo(res);                                        /* libérer la liste */
    return sock;
}
```

Remarque : `getaddrinfo` renvoie **0 en cas de succès** et un code d'erreur sinon (à afficher avec `gai_strerror`, pas avec `perror`).
