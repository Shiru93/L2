# Système et Réseaux : exercices corrigés et expliqués (TD, TP, partiels 2026)

> Toutes les réponses chiffrées (nombres d'affichages, de processus) ont été **obtenues en exécutant les programmes**. Le code a été compilé avec gcc -Wall, et le code avec threads a été passé à ThreadSanitizer.
> Les corrigés officiels de TD1 à TD5 et des partiels 2025/2026 sont dans `n4/sys_expl/`. Ici, on ajoute les **explications**, et on **signale les erreurs** trouvées dans certains corrigés.

---

## TD1 : processus

### Ex. 1 : mousse au chocolat (graphe de dépendances)

Les tâches :
1. casser le chocolat (2) ;
2. le faire fondre (10) ;
3. séparer les œufs (6 × 2) ;
4. mélanger les jaunes et le chocolat (2) ;
5. monter les blancs (6) ;
6. incorporer (10).

1. **Un seul cuisinier** : 2 + 10 + 12 + 2 + 6 + 10 = **42**.
2. **Dépendances** : 1 → 2 ; 2 et 3 (les jaunes) → 4 ; 3 (les blancs) → 5 ; 4 et 5 → 6.
```
1 ──> 2 ──┐
          ├──> 4 ──┐
3 (œufs) ─┤        ├──> 6
          └──> 5 ──┘
```
3. **Autant de cuisiniers qu'on veut** : un cuisinier fait 1 puis 2 (fini à t = 12). Six cuisiniers séparent chacun un œuf (fini à t = 2). Les blancs sont montés de 2 à 8. On mélange de 12 à 14, puis on incorpore de 14 à 24. Il faut donc **24** : c'est la longueur du **chemin critique** 1 → 2 → 4 → 6.

### Ex. 2 : deux fork à la suite
- **3 processus créés** (4 au total) : P0 crée E1, puis P0 et E1 créent chacun un enfant au 2ᵉ fork.
- Affichages (vérifiés) : « Parent 1 » ×1, « Enfant 1 » ×1, « Parent 2 » ×2, « Enfant 2 » ×2, « j'ai terminé » ×4.
- L'ordre de terminaison **n'est pas fixé** : il dépend de l'ordonnanceur.
- Pour que chaque parent attende ses enfants, on ajoute avant le `printf` final :
```c
pid_t p;
while ((p = wait(NULL)) != -1)
    printf("Je suis %d et mon enfant de pid %d est mort.\n", getpid(), p);
```

### Ex. 3 : plein de fork
1. Sans argument : `num_iter = 3`.
2. Avec 2 (vérifié) : **6 processus créés**, **plop ×3, hop ×3, bloup ×4**.
3. En général, à chaque tour, chaque processus vivant crée 2 enfants (le 1ᵉʳ affiche plop), puis affiche hop et meurt. Le nombre de survivants **double** à chaque tour. Pour n tours :
   - processus créés : **2^(n+1) − 2** ;
   - plop = hop = **2^n − 1** ;
   - bloup = **2^n**.

   Vérifié pour n = 1, 2, 3 : (1, 1, 2), (3, 3, 4), (7, 7, 8).
4. **Bonus : pourquoi 5 plop avec `| grep plop`** (vérifié) ? Quand stdout est un **tube**, il est *fully buffered*. Le « plop\n » d'un enfant reste dans son tampon. Au tour suivant, il fait `fork` : ses deux enfants **héritent d'une copie du tampon**, donc du plop. Chaque copie est écrite à la fin du processus correspondant. On compte 4 plop dans le sous-arbre du premier enfant et 1 dans l'autre, soit 5.

---

## TD2

### Ex. 1 : « Qui dit quoi ? » (`./a plop hop hello`, vérifié)
1. `argv = {"./a", "plop", "hop", "hello", NULL}` et argc = 4. `new_args` a 4 cases : `{"/bin/hello", "hop", "hello", NULL}`. Le `memcpy` copie argv[2], argv[3] et le NULL final.
2. Affichages : « Argument 1 : plop », puis « foo » (parent) et « hop hello » (echo dans l'enfant) **dans un ordre quelconque** (compétition sur le terminal), puis « baz » (après le wait). « bar » n'est **jamais** affiché, car l'exec réussit.
3. Avec `execv("a", …)`, l'enfant relance **le même programme** avec `{"/bin/hello", "hop", "hello"}`. Il affiche « Argument 1 : hop », puis relance avec `{"/bin/hello", "hello"}` (« Argument 1 : hello »), puis avec `{"/bin/hello"}`, ce qui affiche le message d'usage sur stderr et renvoie 1. On obtient 3 « foo » et 3 « baz ».
4. Avec `execvp("a", …)`, le nom ne contient pas de `/`, donc on cherche « a » dans le **PATH**. En général il n'y est pas : l'exec **échoue**, l'enfant affiche « bar » et fait `exit(1)`. Le parent affiche foo puis baz.
   ⚠️ Si la sortie est redirigée (fichier ou tube), « Argument 1 : plop » apparaît **deux fois**. L'enfant a hérité du tampon non vidé et le vide au moment de `exit(1)` (vérifié).

### Ex. 2 : forkbomb élaborée (`./encore`, n = 2, p = 3, vérifié)
- **Récurrence** : chacun des n enfants relance le programme avec p − 1. On a u(n, 0) = 0 et u(n, p) = n·(1 + u(n, p − 1)).
- Donc **u(n, p) = n + n² + … + n^p**. Pour (2, 3) : **14 processus créés**.
- « Sortie 1 » est affiché par les processus lancés avec p = 0 : **n^p** fois (8).
- « Sortie 2 » : **0** fois (l'exec réussit).
- « Sortie 3 » est affiché par chaque processus lancé avec p > 0 : 1 + n + … + n^(p−1) fois (**7**).
- Vérifié aussi pour (3, 2) : 12 processus créés, 9 « Sortie 1 », 4 « Sortie 3 ».

---

## TD3 : threads, introduction

### Ex. 1 : passer au type `void *(*)(void *)` (les 3 méthodes testées : 6 et 7 donnent 29)

**Méthode 1 : variables globales**
```c
int n, m, r;
void *f(void *arg) {
    r = n * m - (n + m);
    return NULL;
}
/* main : scanf dans n et m ; f(NULL) ; printf r */
```

**Méthode 2 : tableau en argument, résultat sur le tas**
```c
void *f(void *arg) {
    int *t = arg;                          /* t[0] = n, t[1] = m */
    int *r = malloc(sizeof(int));
    *r = t[0] * t[1] - (t[0] + t[1]);
    return r;
}
/* main : */
int t[2];
scanf("%d", &t[0]); scanf("%d", &t[1]);
int *r = f(t);
printf("r = %d\n", *r);
free(r);                                   /* c'est main qui libère */
```

**Méthode 3 : structure dans la pile de main**
```c
struct calc { int a, b, res; };
void *f(void *arg) {
    struct calc *c = arg;
    c->res = c->a * c->b - (c->a + c->b);
    return NULL;
}
/* main : */
struct calc c;
scanf("%d", &c.a); scanf("%d", &c.b);
f(&c);
printf("r = %d\n", c.res);
```

> 💡 Ce sont exactement les 3 façons de faire communiquer un thread avec `main` : les globales (simple, mais partagé par tous), un résultat sur le tas récupéré par `pthread_join`, ou une structure dont on passe l'adresse.

### Ex. 2 : bons ou mauvais exemples (cas 1 à 5 exécutés plusieurs fois)
1. **hop puis plop**, toujours : `main` attend le thread avec `join` avant d'afficher plop.
2. **Imprévisible** : pas de `join`. Si `main` fait `return 0` avant que le thread ait affiché, le processus se termine et le thread meurt avec lui. On a observé « plop » seul, ou « plop hop ». (Bonus : hop peut même être affiché pendant la terminaison.)
3. **Imprévisible** : comme le 2 (pas de `join`). En plus, si le thread a le temps de s'exécuter, il envoie **SIGTERM à tout le processus** : `kill(getpid(), …)` vise le **processus**, donc `main` aussi, et le statut de sortie devient « tué par le signal 15 ». On a observé « plop » seul, ou « plop hop ».
4. **hop puis plop**, correct : `ch` est dans la pile de `main`, qui est toujours vivant pendant le thread (grâce au `join`). Petit défaut : `printf(ch)` utilise une donnée comme **chaîne de format**. Si elle contenait un `%`, ce serait un bug (et une faille de sécurité). Il faut écrire `printf("%s", ch)`.
5. **hop puis plop**, correct : la chaîne est **allouée sur le tas**, renvoyée par le thread, récupérée par `join`, puis libérée. Même remarque sur `printf(ret)`.
6. **Comportement indéfini** : le thread renvoie l'adresse de `ch`, un **tableau local**, qui est détruit quand la fonction se termine. gcc le signale d'ailleurs (« function returns address of local variable »). Le `printf(ret)` peut afficher n'importe quoi, ou planter.

### Ex. 3 : somme et produit en parallèle (testé : somme 55 et produit 3628800 pour 1..10)
```c
struct tableau {
    unsigned *tab;
    size_t taille;
};

void *somme_tab_thread(void *arg) {
    struct tableau *t = arg;
    long unsigned *s = malloc(sizeof(long unsigned));
    *s = 0;
    for (size_t i = 0; i < t->taille; i++)
        *s += t->tab[i];
    return s;
}

void *produit_tab_thread(void *arg) {
    struct tableau *t = arg;
    long unsigned *p = malloc(sizeof(long unsigned));
    *p = 1;
    for (size_t i = 0; i < t->taille; i++)
        *p *= t->tab[i];
    return p;
}

int main(void) {
    unsigned tab[N];
    remplir_tab(tab, 10);
    struct tableau t = { .tab = tab, .taille = 10 };
    pthread_t ts, tp;
    pthread_create(&ts, NULL, somme_tab_thread, &t);
    pthread_create(&tp, NULL, produit_tab_thread, &t);
    void *rs, *rp;
    pthread_join(ts, &rs);
    pthread_join(tp, &rp);
    printf("somme : %lu\n", *(long unsigned *) rs);
    printf("produit : %lu\n", *(long unsigned *) rp);
    free(rs);                              /* pas de fuite : on libère les deux résultats */
    free(rp);
    return 0;
}
```
- Une **seule** structure suffit pour les deux threads : ils ne font que **lire** le tableau, il n'y a donc pas de compétition.
- `t` peut rester dans la pile de `main`, car `main` attend les deux threads.

---

## TD4 : sémaphores

### Ex. 1 : à analyser avec la grille suivante
Pour chaque cas : (a) quel thread peut avancer au départ (sémaphore > 0) ? (b) suivre les `wait` et `post` alternés ; (c) conclure.

Avec `hop` (wait sem2 → res = … → post sem1) et `plop` (wait sem1 → printf → post sem2) :
- **X = 0, Y = 1** : hop écrit 42, plop affiche 42, hop écrit 93, plop affiche 93. Le comportement est **déterministe**.
- **X = 1, Y = 1** : plop peut afficher **avant** que hop ait écrit. Il y a **compétition** (il peut afficher 0).
- **X = 0, Y = 0** : les deux attendent dès le départ : **deadlock**.
- **X = 0, Y = 2** : hop peut écrire 42 **puis** 93 avant que plop lise, donc compétition (« 93 93 » est possible).
- **Incréments protégés par sem1** : avec X = 1, on obtient **6** (exclusion mutuelle correcte). Avec X = 2, deux threads peuvent être dans la section critique en même temps, d'où une **compétition** (le résultat peut être < 6). Avec X = 0 : **deadlock** dès le premier `wait`.

### Ex. 2 : A puis B (puis C)
Vérifié : l'affichage est toujours `A B C`, même en créant les threads dans l'ordre C, B, A.
```c
sem_t a_fini, b_fini;                         /* initialisés à 0 */
void *tA(void *arg) { boulot(100000); printf("A\n"); sem_post(&a_fini); return NULL; }
void *tB(void *arg) { boulot(100000); sem_wait(&a_fini); printf("B\n"); sem_post(&b_fini); return NULL; }
void *tC(void *arg) { boulot(100000); sem_wait(&b_fini); printf("C\n"); return NULL; }
```
Le `boulot` est fait **avant** le `sem_wait` : les threads travaillent donc **en parallèle**, et seul l'affichage est ordonné.
**Risque si `main` n'attend pas (pas de join)** : `main` retourne, le processus meurt, et les threads aussi.

### Ex. 3 : deadlock
- f1 prend sem[0] puis sem[1] ; f2 prend sem[1] puis sem[0].
- Si f1 prend sem[0] **et** f2 prend sem[1] avant que l'autre ait fini, chacun attend l'autre pour toujours : c'est un **interblocage**.
- Les autres scénarios (l'un des deux prend les deux sémaphores avant que l'autre commence) se passent bien.
- **Correction** : prendre les sémaphores **dans le même ordre** dans les deux threads.

---

## TD5

### Ex. 1 : coiffeur endormi (logique testée)
```c
int num_chaises_vides = NUM_CHAISES;
pthread_mutex_t mut_chaises;          /* protège num_chaises_vides */
sem_t clients_prets;                  /* = 0 : nombre de clients assis qui attendent */
sem_t coiffeur_pret;                  /* = 0 : le coiffeur appelle un client */

void *coiffeur(void *arg) {
    for (;;) {
        sem_wait(&clients_prets);             /* dort s'il n'y a personne */
        pthread_mutex_lock(&mut_chaises);
        num_chaises_vides++;                  /* le client quitte sa chaise */
        pthread_mutex_unlock(&mut_chaises);
        sem_post(&coiffeur_pret);             /* « au suivant ! » */
        coiffer();
    }
}
void *client(void *arg) {
    for (;;) {
        pthread_mutex_lock(&mut_chaises);
        if (num_chaises_vides > 0) {
            num_chaises_vides--;              /* il s'assoit */
            pthread_mutex_unlock(&mut_chaises);
            sem_post(&clients_prets);         /* réveille le coiffeur si besoin */
            sem_wait(&coiffeur_pret);         /* attend d'être appelé */
            bavarder_avec_le_coiffeur();
        } else {
            pthread_mutex_unlock(&mut_chaises);   /* salle pleine : il repart */
        }
    }
}
```
Les deux « ressources » sont un client disponible (`clients_prets`) et le coiffeur disponible (`coiffeur_pret`).

### Ex. 2 : l'oracle et le singe
1. Le singe met 2 unités de temps, l'oracle 7, et la solution est 3. Le singe écrit 0 à t = 2, 1 à t = 4, 2 à t = 6, 3 à t = 8, 4 à t = 10… L'oracle lit `proposition` quand il commence une vérification : à t ≈ 0 (−1), puis à t = 7 (2), puis à t = 14 (6)… **Il ne voit jamais 3**, et le programme peut tourner indéfiniment. De plus, `main` ne fait pas `join`, et `trouve` et `proposition` sont partagés sans protection.
2. **Alternance stricte** : deux sémaphores, `prop_prete` (= 0) et `verif_faite` (= 1). Le singe fait `wait(verif_faite)`, invente, puis `post(prop_prete)`. L'oracle fait `wait(prop_prete)`, vérifie, puis `post(verif_faite)`. **Inconvénient** : aucun parallélisme, le singe attend pendant la vérification.
3. **Le singe prépare la suivante pendant la vérification** : le singe invente **hors** de toute attente dans une variable locale, puis fait `wait(verif_faite)`, recopie dans `proposition`, et `post(prop_prete)`. C'est un tampon à une place (producteur/consommateur avec N = 1).
4. **Avec une file non bornée** : c'est le producteur/consommateur sans limite de places. On a un mutex sur la file et un sémaphore `nb_props` (= 0). Le singe fait `lock` / `enfiler` / `unlock` / `post(nb_props)`. L'oracle fait `wait(nb_props)` / `lock` / `defiler` / `unlock` / vérifier.

### Ex. 3 : lecteurs et écrivains
1. a) Les lecteurs arrivent à t = 0, 1 et 2, l'écrivain à t = 1. Le 1ᵉʳ lecteur prend la bibliothèque. L'écrivain attend. Les lecteurs 2 et 3 **entrent** (la bibliothèque est déjà « allumée »). Le dernier sort à t = 4. L'écrivain écrit de 4 à 9.
   b) Un écrivain à t = 0, deux lecteurs à t = 1 : les lecteurs attendent jusqu'à t = 5, puis lisent ensemble de 5 à 7.
2. **Famine** : deux lecteurs qui se relaient (L1 lit de 0 à 2 et revient à 1, L2 lit de 1 à 3 et revient à 2…). La bibliothèque n'est jamais vide, et l'écrivain attend pour toujours.
3. **Priorité aux écrivains** : un sémaphore `tourniquet` (= 1). Code testé (800 lectures, 40 écritures, aucune lecture incohérente) :
```c
/* écrivain */ sem_wait(&tourniquet); sem_wait(&bib_est_vide);
               ecrire();
               sem_post(&bib_est_vide); sem_post(&tourniquet);
/* lecteur : en entrant */ sem_wait(&tourniquet); sem_post(&tourniquet);
               /* puis le code habituel (le premier allume, le dernier éteint) */
```

---

## TD6 : lire des octets avec read (pas de corrigé officiel dans ton dossier)

Tout le code a été testé (avec valgrind : aucune erreur, aucune fuite).

### Ex. 1 : des fonctions de lecture « maison »

**1. `mon_getc`**
```c
#define EOF -1
int mon_getc(int fd) {
    unsigned char c;                      /* unsigned : l'octet 0xff ne doit pas devenir -1 */
    if (read(fd, &c, 1) != 1) return EOF;
    return c;                             /* une valeur entre 0 et 255 */
}
```
**Pourquoi un `int` et pas un `char` ?** Il faut **257** valeurs distinctes : les 256 octets possibles, plus `EOF`. Un `char` n'en a que 256. Avec un `char`, l'octet 0xff (255) serait confondu avec EOF (−1) si `char` est signé ; et si `char` est non signé, EOF (−1) deviendrait 255 et ne serait jamais détecté.

**2. `mon_get_nonblank_c`** : on lit tant que le caractère est un blanc (espace, `\t`, `\n`, `\r`, `\v`, `\f`).
```c
int mon_get_nonblank_c(int fd) {
    int c;
    while ((c = mon_getc(fd)) != EOF && est_blanc(c))
        ;
    return c;
}
```

**3. `mon_gets`**
```c
void mon_gets(int fd, char *buf) {
    int c;
    while ((c = mon_getc(fd)) != EOF && c != '\n')
        *buf++ = c;
    *buf = '\0';
}
```
**Pourquoi « ne jamais utiliser gets » ?** La fonction ne connaît **pas la taille du tampon**. Une ligne plus longue déborde (*buffer overflow*) et écrase la mémoire qui suit. C'est une faille de sécurité classique : quelqu'un qui contrôle l'entrée peut faire planter le programme, ou pire.

**4. `mon_fgets`** (testé : lit « bonjour\n », puis « le monde\n »)
```c
char *mon_fgets(int fd, char *buf, size_t size) {
    size_t i = 0;
    int c;
    if (size == 0) return NULL;
    while (i < size - 1 && (c = mon_getc(fd)) != EOF) {
        buf[i++] = c;
        if (c == '\n') break;             /* la fin de ligne est gardée */
    }
    if (i == 0) return NULL;              /* fin de fichier sans rien lire */
    buf[i] = '\0';
    return buf;
}
```

**5. `lire_nat`**
```c
int lire_nat(int fd, unsigned *n) {
    int c = mon_get_nonblank_c(fd);
    if (c == EOF) return EOF;
    if (c < '0' || c > '9') return 0;
    *n = 0;
    while (c >= '0' && c <= '9') {
        *n = 10 * *n + (c - '0');
        c = mon_getc(fd);
    }
    return 1;
}
```
**Le « petit problème »** : pour savoir que le nombre est fini, on doit lire **un caractère de trop** (le premier non-chiffre). Ce caractère est **perdu** : on ne peut pas le « remettre » dans le fichier. Vérifié : sur « 42;7 », on lit 42, et la lecture suivante donne « 7 », pas « ; ». Second problème : aucun contrôle du **dépassement** (un nombre trop grand pour un `unsigned` « boucle »).

**6. `lire_nat_bin`** : il faut lire exactement 4 octets, en **bouclant**, car `read` peut en renvoyer moins sur un tube ou un terminal.
```c
int lire_nat_bin(int fd, unsigned *n) {
    unsigned char *p = (unsigned char *) n;
    size_t lus = 0;
    while (lus < sizeof(unsigned)) {
        ssize_t r = read(fd, p + lus, sizeof(unsigned) - lus);
        if (r <= 0) return EOF;
        lus += r;
    }
    return 1;
}
```
Testé : les octets `01 00 00 00 e7 07 00 00` donnent 1 puis 2023 sur une machine petit-boutiste.

### Ex. 2 : un `getchar` avec tampon
```c
int getchar(void) {
    struct flux_stdin *f = stdin;
    if (f->buffer == NULL) {                                  /* 1. allocation au premier appel */
        f->buffer = malloc(f->bufsz);
        if (f->buffer == NULL) return EOF;
    }
    if (f->last_read_char == NULL || f->last_read_char < f->next_char) {  /* 2. tampon épuisé */
        if (f->eof) return EOF;
        ssize_t n = read(0, f->buffer, f->bufsz);             /* un seul gros read */
        if (n <= 0) { f->eof = 1; return EOF; }
        f->next_char = f->buffer;
        f->last_read_char = f->buffer + n - 1;
    }
    return (unsigned char) *f->next_char++;                   /* 3. on renvoie et on avance */
}
```

**4. `ungetchar`** : on **recule** `next_char` d'une case et on y remet le caractère. C'est toujours possible juste après un `getchar`, car la case précédente est dans le tampon.
```c
int ungetchar(int c) {
    struct flux_stdin *f = stdin;
    if (c == EOF || f->next_char == NULL || f->next_char == f->buffer)
        return EOF;                                           /* rien à remettre */
    *--f->next_char = c;
    return c;
}
```

**5. L'avantage** : beaucoup **moins d'appels système**. Un `read` de 1 octet par caractère coûte un passage dans le noyau à chaque fois. Ici, un seul `read` remplit le tampon pour jusqu'à 1024 caractères. Vérifié : lire « 123;456 » caractère par caractère n'a demandé qu'**un seul** `read`.

**6. `lire_nat` corrigé** : après la boucle, on fait `ungetchar(c)` pour **rendre** le premier non-chiffre. Vérifié : « 123;456 » donne 123, puis le séparateur « ; », puis 456.

---

## TD7 : pipe et dup2

### Ex. 1 : les 6 cas (tous exécutés ; le cas 6 avec `sleep(2)` au lieu de `sleep(100)`)
Rappel du squelette : `tube` est créé avant le `fork`, l'enfant exécute `enfant()`, le parent exécute `parent()` puis `wait`.

| Cas | Ce que font l'enfant et le parent | Comportement observé |
|---|---|---|
| 1 | l'enfant écrit « foo\n » et « bar\n » puis ferme ; le parent lit **en boucle** jusqu'à `read == 0` | affiche **foo bar**, puis tout se termine normalement |
| 2 | pareil, mais le parent ne fait **qu'un seul** `read` | en pratique **foo bar** (200 essais sur 200), mais **rien ne le garantit** : si le parent lit entre les deux `write`, il n'affiche que foo. Un tube ne préserve pas les bords des messages |
| 3 | l'enfant ferme `tube[1]` **avant** d'écrire | ses `write` échouent (descripteur fermé, non testé). Le parent lit 0 (plus aucun écrivain) : **rien n'est affiché** |
| 4 | le parent ferme `tube[0]` **puis** lit dedans | son `read` renvoie **−1** (descripteur fermé), et `write(1, buff, -1)` échoue aussi. Comme plus personne ne peut lire le tube, l'enfant reçoit **SIGPIPE** dès son premier `write` : « enfant tué par signal 13 » |
| 5 | l'enfant redirige stdout vers le tube (`dup2`, puis ferme `tube[1]`) et fait `printf` ; le parent redirige stdin et lit avec `scanf` | affiche **foo bar**, puis le `scanf` voit la fin de fichier et tout se termine |
| 6 | comme 5, mais l'enfant **ne ferme pas `tube[1]`** après le `dup2`, puis dort 100 s | affiche **foo bar**, puis **reste bloqué 100 s** : l'enfant garde une extrémité d'écriture ouverte, donc le parent ne voit pas la fin de fichier. « lol » s'affiche seulement quand l'enfant meurt |

> ⚠️ Le squelette fait `if (WTERMSIG(stat))` sans tester `WIFSIGNALED(stat)` d'abord. `WTERMSIG` n'a de sens que si l'enfant a été tué par un signal. Il faut écrire `if (WIFSIGNALED(stat)) …`.

### Ex. 2 : afficher l'environnement trié par `sort` (testé)
```c
extern char **environ;
int main(void) {
    int tube[2];
    if (pipe(tube) < 0) { perror("pipe"); return 1; }
    switch (fork()) {
    case -1: perror("fork"); return 1;
    case 0:                                  /* enfant : sort lit dans le tube */
        close(tube[1]);
        dup2(tube[0], 0); close(tube[0]);
        execlp("sort", "sort", NULL);
        perror("execlp"); exit(1);
    }
    close(tube[0]);                          /* parent : écrit l'environnement */
    for (char **e = environ; *e != NULL; e++) {
        write(tube[1], *e, strlen(*e));
        write(tube[1], "\n", 1);
    }
    close(tube[1]);                          /* indispensable : sinon sort attend pour toujours */
    wait(NULL);
    return 0;
}
```

---

## TD8 : opérations bit à bit et boutisme (pas de corrigé officiel dans ton dossier)

### Ex. 1 (testé avec n = 0x12345678)
```c
uint32_t m = n << 2;                       /* 1. n × 4 */
uint32_t q = n >> 1, r = n & 1;            /* 2. division par 2 */
uint32_t q = n >> 4, r = n & 0xf;          /* 3. division par 16 (= 2^4 ; reste = les 4 bits de poids faible) */
uint8_t oct = n >> 24;                     /* 4. octet de poids fort : 0x12 */
uint8_t oct = (n >> 16) & 0xff;            /* 5. 2e octet le plus fort : 0x34 */
uint8_t b = n >> 31;                       /* 6. bit de poids le plus fort */
for (int i = 31; i >= 0; i--)              /* 7. tous les bits, du poids fort au poids faible */
    putchar(((n >> i) & 1) ? '1' : '0');
uint32_t rot = (n << 16) | (n >> 16);      /* 8. échange des deux moitiés : 0x56781234 */
```

> 💡 Décaler à gauche de k multiplie par 2^k, décaler à droite de k divise par 2^k, et `n & (2^k − 1)` donne le reste.

### Ex. 2 : fonctions de conversion
On inverse l'ordre des 4 octets :
```c
uint32_t swap32(uint32_t n) {
    return (n >> 24) | ((n >> 8) & 0xff00) | ((n << 8) & 0xff0000) | (n << 24);
}
/* Sur une machine PETIT-boutiste : */
uint32_t machine_to_big32(uint32_t n)    { return swap32(n); }
uint32_t big_to_machine32(uint32_t n)    { return swap32(n); }   /* l'inversion est sa propre réciproque */
uint32_t machine_to_little32(uint32_t n) { return n; }           /* rien à faire */
uint32_t little_to_machine32(uint32_t n) { return n; }
```
**Sur une machine gros-boutiste, c'est l'inverse** : les conversions vers et depuis le gros-boutiste ne font rien, et celles vers et depuis le petit-boutiste appellent `swap32`. Vérifié : `machine_to_big32(n) == htonl(n)` sur x86.

Pour savoir si la machine est petit-boutiste :
```c
uint16_t x = 1;
uint8_t premier;
memcpy(&premier, &x, 1);
int petit_boutiste = (premier == 1);       /* le 1er octet en mémoire est-il le poids faible ? */
```

---

## TD9 : UDP et sérialisation (pas de corrigé officiel dans ton dossier)

### Ex. 1 : le protocole CRIP en UDP
1. **A doit connaître** : l'adresse IP de B, le **port** de B, et le protocole transport (UDP). Choix possibles : **port 5555**, une chaîne de **500 octets au plus**, **sans `'\0'`** (le datagramme a déjà une longueur, donc la fin du message est connue), en ASCII.
2. **Les appels, dans l'ordre** :

| Serveur B | Client A |
|---|---|
| `socket(AF_INET, SOCK_DGRAM, 0)` → descripteur | `socket(AF_INET, SOCK_DGRAM, 0)` → descripteur |
| `bind(sock, {INADDR_ANY, port 5555})` | (pas de bind : port éphémère) |
| boucle : `recvfrom(sock, buf, 500, …)` → les octets **et l'adresse et le port de A** | `sendto(sock, chaîne, longueur, {IP de B, 5555})` |
| passer en majuscules, puis 3 fois : `sendto(sock, buf, n, adresse de A)` et `sleep(1)` | 3 fois : `recvfrom(sock, buf, 500, …)` → la réponse |
| (jamais de close : boucle infinie) | `close(sock)` |

3. **Le problème** : pendant qu'il répond à un client, le serveur passe 2 secondes dans des `sleep`. Pendant ce temps, il ne lit pas les autres requêtes. Si une requête arrive chaque seconde, elles s'accumulent et les clients attendent de plus en plus longtemps. **Solution** : traiter chaque requête dans un **processus enfant** (`fork`) ou un **thread**, pendant que la boucle principale retourne tout de suite à `recvfrom`. Testé avec un `fork` par requête : deux clients servis **en même temps** (2,4 s au total au lieu d'environ 4,4 s).

### Ex. 2 : alignement et remplissage (vérifié avec `offsetof` et `sizeof`)
1. Sur la pile (de 0x…24 à 0x…2f) :

| Octets | Contenu |
|---|---|
| 24, 25 | `s` (uint16_t) |
| 26 | **perdu** (padding) |
| 27 | `d` |
| 28 à 2b | `n` (uint32_t) |
| 2c, 2d, 2e | **perdus** |
| 2f | `c` |

2. **`struct s1`** : alignement **4**, taille **12**.
   - s[3] aux octets 0 à 2 ;
   - **padding** à l'octet 3 ;
   - i (int16_t) aux octets 4 et 5 ;
   - d à l'octet 6 ;
   - **padding** à l'octet 7 ;
   - n (uint32_t) aux octets 8 à 11.

   **`struct s2`** : alignement **8**, taille **40**.
   - c à l'octet 0, puis **7 octets de padding** ;
   - x (double) aux octets 8 à 15 ;
   - k (uint16_t) aux octets 16 et 17, puis **6 octets de padding** ;
   - p (pointeur) aux octets 24 à 31 ;
   - d à l'octet 32, puis **7 octets de padding final** (pour que la structure suivante, dans un tableau, soit encore alignée sur 8).

   💡 En rangeant les champs du plus grand au plus petit (x, p, k, c, d), s2 ne ferait plus que 24 octets.

### Ex. 3 : les films
1. La taille de `short` et `int` **dépend de la machine**. `uint16_t` et `uint32_t` ont une taille **fixe**, ce qui est indispensable pour que deux machines se comprennent.
2. nom aux octets 0 à 60, **3 octets de padding** (61 à 63), duree aux octets 64 à 67, annee aux octets 68 et 69, et **2 octets de padding final**. Total : **72 octets** pour 67 octets utiles.
3. `sendto(sock, &f, sizeof(struct film), …)` envoie la structure **telle qu'elle est en mémoire** : le padding (octets de valeur indéfinie), et les entiers dans le **boutisme de la machine**. Une machine différente (autre boutisme ou autres règles d'alignement) lira n'importe quoi.
4. **Protocole** : 67 octets, avec le nom (61 octets, `'\0'` compris), puis la durée (4 octets, ordre réseau), puis l'année (2 octets, ordre réseau). Code testé :
```c
#define FILM_SZ (61 + 4 + 2)
void htonfilm(const struct film *src, uint8_t *dest) {
    memcpy(dest, src->nom, 61);
    uint32_t d = htonl(src->duree); memcpy(dest + 61, &d, 4);
    uint16_t a = htons(src->annee); memcpy(dest + 65, &a, 2);
}
void ntohfilm(const uint8_t *src, struct film *dest) {
    memcpy(dest->nom, src, 61);
    dest->nom[60] = '\0';                  /* ne jamais faire confiance à ce qui vient du réseau */
    uint32_t d; memcpy(&d, src + 61, 4); dest->duree = ntohl(d);
    uint16_t a; memcpy(&a, src + 65, 2); dest->annee = ntohs(a);
}
```
5. **Titre de longueur variable** : dans la structure, `char *nom` (alloué). Dans le message : **longueur du titre (2 octets, ordre réseau) | titre (sans `'\0'`) | durée (4) | année (2)**. Le film « Z » ne prend alors que **9 octets** (testé).
```c
void htonfilm2(const struct film2 *src, uint8_t *dest) {
    uint16_t len = strlen(src->nom), l = htons(len);
    memcpy(dest, &l, 2);
    memcpy(dest + 2, src->nom, len);
    uint32_t d = htonl(src->duree); memcpy(dest + 2 + len, &d, 4);
    uint16_t a = htons(src->annee); memcpy(dest + 6 + len, &a, 2);
}
void ntohfilm2(const uint8_t *src, struct film2 *dest) {   /* dest->nom est alloué : à libérer */
    uint16_t l; memcpy(&l, src, 2);
    uint16_t len = ntohs(l);
    dest->nom = malloc(len + 1);
    memcpy(dest->nom, src + 2, len);
    dest->nom[len] = '\0';
    uint32_t d; memcpy(&d, src + 2 + len, 4); dest->duree = ntohl(d);
    uint16_t a; memcpy(&a, src + 6 + len, 2); dest->annee = ntohs(a);
}
```
**Le champ longueur est-il nécessaire en UDP ?** Pas forcément : un datagramme a une taille connue (valeur de retour de `recvfrom`). Si le titre est **le dernier** champ du message, sa longueur se déduit de la taille totale. Mais si le titre est au milieu (comme ici), il faut sa longueur pour savoir où commencent les champs suivants. En **TCP**, le champ longueur est indispensable, puisqu'il n'y a pas de bords de messages.

---

## TD10 : protocoles sur TCP (pas de corrigé officiel dans ton dossier)

### Ex. 1 : nombre d'octets connu à l'avance
**1. `exact_read`** (testé)
```c
ssize_t exact_read(int fd, void *buf, size_t nbytes) {
    size_t tot = 0;
    while (tot < nbytes) {
        ssize_t r = read(fd, (char *) buf + tot, nbytes - tot);
        if (r < 0) return -1;
        if (r == 0) break;                 /* fin de fichier : on renvoie ce qu'on a lu */
        tot += r;
    }
    return tot;
}
```
**2. Cette stratégie est-elle adaptée ?**
- **Tirage de 10 lettres → mot le plus long** : **oui** pour la requête (exactement 10 octets). Pour la réponse, le mot a une longueur variable : on envoie d'abord sa longueur (1 octet), puis les lettres. Ou bien on fixe un maximum (par exemple 10 octets, complétés par des `'\0'`).
- **Échecs** : **oui**. Un coup tient en **4 octets** (case de départ et case d'arrivée, par exemple « e2e4 ») ; on peut ajouter 1 octet pour la promotion d'un pion. Chaque joueur lit exactement 5 octets à son tour.
- **Numéro d'étudiant → prénom et nom** : **oui** pour la requête (un entier de 4 octets, ou 8 chiffres). La réponse est de longueur variable : il faut **annoncer les longueurs** (1 octet pour la longueur du prénom, puis le prénom, puis la même chose pour le nom), ou fixer un maximum.
- **Nom de fichier → contenu** : **non** tel quel, car la taille d'un fichier est arbitraire. Il faut **annoncer la taille** dans un en-tête de taille fixe (voir l'ex. 2), ou fermer la connexion à la fin.

### Ex. 2 : petit protocole de transfert de fichier
1. Le serveur fait `socket`, `bind` (port connu), `listen`, puis `accept`, qui est bloquant. Le client fait `socket`, puis `connect` vers l'adresse IP et le port du serveur. Les systèmes d'exploitation échangent les **3 poignées de main**, puis `accept` renvoie une socket connectée à ce client.
2. a) **Requête** : la **longueur du nom sur 1 octet**, puis le nom, sans `'\0'`. Le serveur lit 1 octet, puis exactement cette longueur : il **sait donc quand s'arrêter**. Autre possibilité : un nom terminé par `'\n'`, lu octet par octet.
   b) **Un seul fichier par connexion** : le serveur peut simplement **fermer la connexion** à la fin du contenu. Le client n'a pas besoin de connaître la taille : il lit jusqu'à `read == 0`.
   - i) Vers la sortie standard : `while ((n = read(s, buf, sizeof buf)) > 0) write(1, buf, n);`
   - ii) En RAM, avec un tampon qui **double** quand il est plein (testé sur 100 000 octets, sans fuite) :
```c
char *lire_tout(int fd, size_t *taille) {
    size_t cap = 1024, tot = 0;
    char *buf = malloc(cap);
    if (buf == NULL) return NULL;
    ssize_t n;
    while ((n = read(fd, buf + tot, cap - tot)) > 0) {
        tot += n;
        if (tot == cap) {                          /* plein : on double la capacité */
            char *nouveau = realloc(buf, 2 * cap);
            if (nouveau == NULL) { free(buf); return NULL; }
            buf = nouveau;
            cap *= 2;
        }
    }
    if (n < 0) { free(buf); return NULL; }
    *taille = tot;
    return buf;
}
```
3. **Plusieurs requêtes et des erreurs** : on ne peut plus fermer la connexion pour signaler la fin. Le serveur commence donc chaque réponse par un **en-tête de taille fixe (5 octets)** :
   - **statut** sur 1 octet : 0 = ok, 1 = fichier non trouvé, 2 = permission refusée ;
   - **taille** du contenu sur 4 octets, en ordre réseau (0 en cas d'erreur) ;
   - puis exactement « taille » octets de contenu.

   Le client ferme la connexion quand il n'a plus de requête : côté serveur, la lecture de la longueur du nom renvoie alors 0. Code serveur (testé avec 4 requêtes sur une même connexion : un fichier présent, un absent, un en `chmod 000`, puis de nouveau le premier) :
```c
void servir(int s) {
    uint8_t len;
    char nom[256];
    while (exact_read(s, &len, 1) == 1) {          /* 0 octet : le client a fermé */
        if (len == 0 || exact_read(s, nom, len) != len) return;
        nom[len] = '\0';
        uint8_t entete[5] = { 0, 0, 0, 0, 0 };
        int fd = open(nom, O_RDONLY);
        if (fd < 0) {
            entete[0] = (errno == EACCES) ? 2 : 1;  /* permission refusée ou fichier absent */
            exact_write(s, entete, 5);
            continue;
        }
        struct stat st;
        fstat(fd, &st);                             /* taille du fichier */
        uint32_t taille = htonl((uint32_t) st.st_size);
        memcpy(entete + 1, &taille, 4);
        exact_write(s, entete, 5);
        char buf[4096]; ssize_t n;
        while ((n = read(fd, buf, sizeof buf)) > 0) exact_write(s, buf, n);
        close(fd);
    }
}
```
Côté client : `write` de la requête (longueur + nom), puis `exact_read(s, entete, 5)`, puis `exact_read` de « taille » octets. `exact_write` est le pendant de `exact_read` : une boucle de `write` jusqu'à avoir tout écrit.

### Ex. 3 : un exemple de poll
1. **Ce que fait le programme** : l'enfant exécute `tr a-z A-Z` (mise en majuscules), avec son entrée reliée à `tube1` et sa sortie à `tube2`. Le parent recopie ce qu'on tape dans `tube1`, et ce qui sort de `tube2` sur l'écran. On tape « bonjour », on voit « BONJOUR ». **`poll`** permet au parent d'attendre **en même temps** sur le terminal et sur `tube2`, sans savoir à l'avance lequel aura des données en premier. Avec deux `read` bloquants à la suite, il resterait bloqué sur l'un pendant que l'autre a des données.
2. **Le problème de bufferisation** : la sortie de `tr` n'est pas un terminal mais un tube. Elle est donc **fully buffered**, et `tr` n'écrirait qu'une fois son tampon plein (4096 octets), ou à sa terminaison. Le parent n'afficherait rien pendant qu'on tape. `stdbuf -oL` force `tr` à écrire **ligne par ligne**.
3. **Terminer avec Ctrl-D** (version testée avec une entrée redirigée : affiche « BONJOUR » et « LE MONDE », puis se termine) :
```c
if (fds[0].revents & (POLLIN | POLLHUP)) {
    n = read(0, buff, sizeof(buff));
    if (n <= 0) {                     /* Ctrl-D : read renvoie 0 */
        close(tube1[1]);              /* tr reçoit la fin de fichier et se termine */
        fds[0].fd = -1;               /* poll ignore désormais l'entrée standard */
    } else
        write(tube1[1], buff, n);
}
if (fds[1].revents & (POLLIN | POLLHUP)) {
    n = read(tube2[0], buff, sizeof(buff));
    if (n <= 0) break;                /* tr a fini : on sort de la boucle */
    write(1, buff, n);
}
/* après la boucle : close(tube2[0]); wait(NULL); */
```
> ⚠️ Sur un **terminal**, Ctrl-D ne met pas POLLHUP : `poll` signale **POLLIN** et `read` renvoie **0**. C'est pourquoi on teste `read == 0`, et pas seulement POLLHUP. Dans le programme d'origine, un Ctrl-D fait juste un `write` de 0 octet, et le programme continue d'attendre : il **ne se termine jamais**. Si l'entrée est redirigée depuis un fichier ou un tube, c'est pire : la fin de fichier est permanente, `poll` se réveille sans arrêt, et le programme **tourne en boucle** (attente active).

---

## Partiel 1, mars 2026 (corrigé officiel commenté)

### Ex. 1 : parallel for (12 pts)
Le code est dans le cours, section 4.3, testé avec n = 100 : tous les `results[i]` sont corrects, et les erreurs d'argument sont bien détectées.
Points qui rapportent :
- tester `argc != 2` ;
- `sscanf(argv[1], "%d", &n) != 1` → message sur **stderr** et `exit` non nul ;
- une `struct worker_arg` **par thread**, allouée sur le tas et libérée **par le thread** ;
- le pas `i += NUM_THREADS` ;
- `join` de tous les threads avant d'afficher ;
- `free(results)`.

### Ex. 2 : fork, wait, kill, exec (6 pts)
Résultat vérifié (sans argument, et avec 5) :
- **prem's** ×1 ;
- **lol** ×n ;
- **der** ×1 (le dernier enfant fait `exec ./a.out 0`) ;
- **plop ×0** : un parent en `wait` est tué par son enfant **avant** d'avoir pu afficher plop ;
- **haha ×0** (l'exec réussit).

À chaque tour, l'enfant tue son parent (`kill(p, SIGKILL)` avec p = PID du parent, mémorisé avant le fork). Le parent, lui, est bloqué dans `wait`.

### Ex. 3 : petit calcul (10 pts)
- **Dépendances** : a, b et c ne dépendent que de x et n ; d dépend de a et b ; e dépend de b et c ; f dépend de d et e.
- Solution : un thread pour b, un thread pour c puis e (qui attend b avec un **sémaphore**), et le thread initial calcule a, `join` b, calcule d, `join` le thread (c, e), puis calcule f.

> ⚠️ **Erreur dans le corrigé officiel** : il crée le 2ᵉ thread avec `f_b` au lieu de **`f_ce`** (`pthread_create(&t_ce, NULL, f_b, &calc);`). La version corrigée a été testée : elle donne bien le même résultat que le calcul séquentiel (86 pour x = 3, n = 2). Il manque aussi un `sem_destroy`.

### Ex. 4 : le cuisinier et les mangeurs (10 pts)
Code officiel testé (version qui se termine) : 7 mangeurs × 20 repas = 140 repas, sans erreur.

Les idées clés :
- un **mutex** pour la marmite ;
- le mangeur qui trouve la marmite **vide** fait `post(marmite_vide)` puis `wait(marmite_pleine)`, **en gardant le mutex**. C'est **voulu** : les autres mangeurs ne doivent pas se servir pendant ce temps, et le cuisinier n'a **pas besoin** du mutex pour remplir. Il n'y a donc pas de deadlock ;
- le cuisinier **cuisine avant** d'attendre `marmite_vide` : il prépare la fournée suivante pendant que les autres mangent.

---

## Partiel 2, mai 2026 (d'après le corrigé de ton dossier)

### Ex. 1 : tâches A à F
D attend A, B **et C** ; E attend C ; F attend D et E. C est consommé **deux fois** : on fait donc deux `sem_post(&sem_C)` (ou on utilise deux sémaphores). On protège les `printf` par un mutex.

### Ex. 2 : sponge (20 pts)
Le programme complet a été **testé** : `sort foo | ./sponge foo` trie bien foo, alors que `sort foo > foo` le **vide**.
```c
int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s FICHIER\n", argv[0]); exit(EXIT_FAILURE); }
    char tmpname[] = "/tmp/sponge.XXXXXX";      /* TABLEAU : mkstemp modifie la chaîne */
    int fdtmp = mkstemp(tmpname);
    if (fdtmp < 0) { perror("mkstemp"); exit(EXIT_FAILURE); }
    dcopy(0, fdtmp);                            /* on lit TOUTE l'entrée d'abord */
    close(fdtmp);
    if (rename(tmpname, argv[1]) < 0) {         /* échoue si les systèmes de fichiers diffèrent */
        int fdin = open(tmpname, O_RDONLY);
        int fdout = open(argv[1], O_WRONLY | O_CREAT | O_TRUNC, 0666);
        if (fdin < 0 || fdout < 0) { perror("open"); exit(EXIT_FAILURE); }
        dcopy(fdin, fdout);
        close(fdin); close(fdout);
        unlink(tmpname);
    }
    return 0;
}
```
**Pourquoi `rename` plutôt qu'une copie ?** `rename` est **atomique** (on voit soit l'ancien fichier, soit le nouveau, jamais un fichier à moitié écrit) et **rapide** (on ne recopie aucun octet).

### Ex. 3 : quiz à 4 joueurs (28 pts)
Les points clés sont dans le corrigé de ton dossier :
- serveur TCP : `accept` ×4, puis on envoie à chacun son numéro sur 1 octet ;
- `write_in_all` : une boucle de `write` sur chaque socket ;
- la question se lit **octet par octet** jusqu'à une ligne vide (`"\n\n"`) ;
- **lire les réponses dans l'ordre 0, 1, 2, 3 est faux** (un joueur lent bloque les autres, et on ne sait plus qui a répondu en premier) : on utilise **`poll`** sur les 4 sockets et on note l'**ordre d'arrivée** ;
- seules les **bonnes** réponses consomment des points (4, 3, 2, 1).
