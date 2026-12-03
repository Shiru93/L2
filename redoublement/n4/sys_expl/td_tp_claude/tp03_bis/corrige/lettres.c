#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef N
#define N 100000000
#endif
#ifndef K
#define K 4
#endif

struct travail {
	const char *texte;
	size_t debut, fin;  /* [debut, fin[ */
	long histo[26];     /* résultat */
};

void *compter(void *arg)
{
	struct travail *w = arg;
	long local[26] = { 0 }; /* sur la pile du thread */
	for (size_t i = w->debut; i < w->fin; ++i)
		++local[w->texte[i] - 'a'];
	for (int l = 0; l < 26; ++l)
		w->histo[l] = local[l];
	return NULL;
}

int main(void)
{
	char *texte = malloc(N);
	long histo[26] = { 0 };
	if (texte == NULL) {
		perror("malloc");
		return 1;
	}
	for (size_t i = 0; i < N; ++i)
		texte[i] = 'a' + (i * i + i / 7) % 26;
	pthread_t th[K];
	struct travail w[K];
	for (size_t d = 0; d < K; ++d) {
		w[d].texte = texte;
		w[d].debut = d * N / K;      /* les K blocs couvrent tout, */
		w[d].fin = (d + 1) * N / K;  /* même si K ne divise pas N */
		if (pthread_create(&th[d], NULL, compter, &w[d]) != 0) {
			fprintf(stderr, "pthread_create\n");
			return 1;
		}
	}
	for (int d = 0; d < K; ++d) {
		pthread_join(th[d], NULL);
		for (int l = 0; l < 26; ++l)
			histo[l] += w[d].histo[l];
	}
	for (int l = 0; l < 26; ++l)
		printf("%c %ld\n", 'a' + l, histo[l]);
	free(texte);
	return 0;
}
