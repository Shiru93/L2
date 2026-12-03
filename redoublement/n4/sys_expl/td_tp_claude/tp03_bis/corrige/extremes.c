#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define N 20

struct tableau { const int *t; int n; };

int *nouveau(int v)
{
	int *p = malloc(sizeof(int));
	if (p == NULL) {
		perror("malloc");
		exit(1);
	}
	*p = v;
	return p;
}

void *minimum(void *arg)
{
	struct tableau *s = arg;
	int m = s->t[0];
	for (int i = 1; i < s->n; ++i)
		if (s->t[i] < m)
			m = s->t[i];
	return nouveau(m);
}

void *maximum(void *arg)
{
	struct tableau *s = arg;
	int m = s->t[0];
	for (int i = 1; i < s->n; ++i)
		if (s->t[i] > m)
			m = s->t[i];
	return nouveau(m);
}

int main(void)
{
	int t[N];
	for (int i = 0; i < N; ++i)
		t[i] = (i * 7919) % 101;
	struct tableau s = { t, N };
	pthread_t a, b;
	void *ra, *rb;
	if (pthread_create(&a, NULL, minimum, &s) != 0
	    || pthread_create(&b, NULL, maximum, &s) != 0) {
		fprintf(stderr, "pthread_create\n");
		return 1;
	}
	pthread_join(a, &ra);
	pthread_join(b, &rb);
	printf("min %d, max %d\n", *(int *) ra, *(int *) rb);
	free(ra);
	free(rb);
	return 0;
}
