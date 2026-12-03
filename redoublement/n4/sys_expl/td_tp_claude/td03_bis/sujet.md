# TD3 bis : threads

> Miroir du **TD3** · résumé §4 · sur papier · 1 h 15 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 3](../cours/cours03.md)

## Exercice 1 : trois façons de passer des données

```c
double puissance(double x, int n);   /* x * x * ... * x, n fois */
```

Fais calculer `puissance(2, 10)` par un thread, de trois façons :

1. avec des variables globales ;
2. avec une structure pour les arguments (pile de `main`) et un résultat alloué sur le tas, récupéré par `pthread_join` ;
3. avec une structure qui contient aussi un champ résultat.

Pourquoi ne peut-on pas simplement passer `x` « dans » le `void *` ?

## Exercice 2 : bon ou mauvais ?

Pour chaque cas : affichage(s) possible(s), ou problème. Les déclarations évidentes et les tests sont omis.

**1.**
```c
void *f(void *arg) { printf("%d\n", *(int *) arg); return NULL; }
int main(void) {
	pthread_t t[3];
	for (int i = 0; i < 3; i++) pthread_create(&t[i], NULL, f, &i);
	for (int i = 0; i < 3; i++) pthread_join(t[i], NULL);
}
```
**2.** Comme le cas 1, avec `int ids[3]`, `ids[i] = i` et `&ids[i]`.

**3.**
```c
void *f(void *arg) { printf("hop\n"); exit(0); }
int main(void) {
	pthread_t t;
	pthread_create(&t, NULL, f, NULL);
	pthread_join(t, NULL);
	printf("plop\n");
}
```
**4.**
```c
void *f(void *arg) { *(int *) arg = 42; return arg; }
int main(void) {
	pthread_t t; int x = 0; void *r;
	pthread_create(&t, NULL, f, &x);
	printf("%d\n", x);
	pthread_join(t, &r);
	printf("%d\n", *(int *) r);
}
```
**5.**
```c
pthread_t lancer(void) {
	int x = 5; pthread_t t;
	pthread_create(&t, NULL, f, &x);   /* f du cas 1 */
	return t;
}
int main(void) { pthread_join(lancer(), NULL); }
```
**6.**
```c
int n = 0;
void *f(void *arg) { n++; return NULL; }
int main(void) {
	pthread_t t;
	pthread_create(&t, NULL, f, NULL);
	pthread_join(t, NULL);
	n++;
	printf("%d\n", n);
}
```
**7.** Comme le cas 6, mais `fork()` au lieu d'un thread : l'enfant fait `n++; exit(0);`, le parent fait `wait(NULL); n++; printf(...)`.

## Exercice 3 : pairs et maximum

`int tab[N]` est rempli par `main`. Deux threads calculent en même temps le **nombre d'éléments pairs** et l'**adresse du plus grand élément**.

1. Définis `struct tranche` (sans copier le tableau).
2. Écris `void *nb_pairs(void *)`, qui renvoie un `size_t` alloué sur le tas.
3. Écris `void *maximum(void *)` **sans aucun malloc**.
4. Écris `main`. Que faut-il libérer, et que ne faut-il surtout **pas** libérer ?
