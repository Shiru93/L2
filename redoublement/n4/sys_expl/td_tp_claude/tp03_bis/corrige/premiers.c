#include <pthread.h>
#include <stdio.h>
#include <time.h>

#ifndef N
#define N 6000000
#endif
#ifndef K
#define K 4
#endif

struct travail {
	int d;
	long compte;
	double duree;
};

int est_premier(int n)
{
	if (n < 2)
		return 0;
	for (int d = 2; (long) d * d <= n; ++d)
		if (n % d == 0)
			return 0;
	return 1;
}

double maintenant(void)
{
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	return t.tv_sec + t.tv_nsec * 1e-9;
}

void *ouvrier(void *arg)
{
	struct travail *w = arg;
	double t0 = maintenant();
	long c = 0;
#ifdef BLOCS
	for (int n = (long) w->d * N / K; n < (long) (w->d + 1) * N / K; ++n)
#else   /* cyclique. Un pas de K pair ne donnerait que des pairs à certains
	 * threads : on distribue des paquets de 1000 nombres. */
	for (int p = w->d * 1000; p < N; p += K * 1000)
		for (int n = p; n < p + 1000 && n < N; ++n)
#endif
			c += est_premier(n);
	w->compte = c;
	w->duree = maintenant() - t0;
	return NULL;
}

int main(void)
{
	pthread_t th[K];
	struct travail w[K];
	long total = 0;
	for (int d = 0; d < K; ++d) {
		w[d].d = d;
		if (pthread_create(&th[d], NULL, ouvrier, &w[d]) != 0) {
			fprintf(stderr, "pthread_create\n");
			return 1;
		}
	}
	for (int d = 0; d < K; ++d) {
		pthread_join(th[d], NULL);
		fprintf(stderr, "thread %d : %.2f s\n", d, w[d].duree);
		total += w[d].compte;
	}
	printf("%ld\n", total);
	return 0;
}
