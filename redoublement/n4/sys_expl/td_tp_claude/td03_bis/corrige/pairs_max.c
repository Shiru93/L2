#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define N 1000

struct tranche {
	const int *tab;
	size_t taille;
};

/* Retourne l'adresse d'un size_t alloué sur le tas. */
void *nb_pairs(void *arg)
{
	const struct tranche *t = arg;
	size_t *r = malloc(sizeof(size_t));
	if (r == NULL) {
		perror("malloc");
		exit(1);
	}
	size_t c = 0;
	for (size_t i = 0; i < t->taille; ++i)
		if (t->tab[i] % 2 == 0)
			++c;
	*r = c;
	return r;
}

/* Retourne l'adresse du plus grand élément, DANS le tableau : rien à allouer. */
void *maximum(void *arg)
{
	const struct tranche *t = arg;
	const int *m = t->tab;
	for (size_t i = 1; i < t->taille; ++i)
		if (t->tab[i] > *m)
			m = t->tab + i;
	return (void *) m;
}

int main(void)
{
	int tab[N];
	for (int i = 0; i < N; ++i)
		tab[i] = (i * 37) % 1009;
	struct tranche t = { tab, N };
	pthread_t a, b;
	void *ra, *rb;
	if (pthread_create(&a, NULL, nb_pairs, &t) != 0
	    || pthread_create(&b, NULL, maximum, &t) != 0) {
		fprintf(stderr, "pthread_create\n");
		return 1;
	}
	pthread_join(a, &ra);
	pthread_join(b, &rb);
	printf("%zu pairs, max %d\n", *(size_t *) ra, *(int *) rb);
	free(ra); /* mais surtout pas free(rb) */
	return 0;
}
