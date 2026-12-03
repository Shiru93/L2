#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

/* ---- méthode 1 : globales ---- */
double g_x, g_r;
int g_n;
double puissance(double x, int n)
{
	double r = 1;
	for (int i = 0; i < n; ++i)
		r *= x;
	return r;
}
void *p1(void *arg)
{
	(void) arg;
	g_r = puissance(g_x, g_n);
	return NULL;
}

/* ---- méthode 2 : structure en entrée, résultat sur le tas ---- */
struct entree { double x; int n; };
void *p2(void *arg)
{
	struct entree *e = arg;
	double *r = malloc(sizeof(double));
	if (r == NULL) {
		perror("malloc");
		exit(1);
	}
	*r = puissance(e->x, e->n);
	return r;
}

/* ---- méthode 3 : structure avec champ résultat ---- */
struct calcul { double x; int n; double r; };
void *p3(void *arg)
{
	struct calcul *c = arg;
	c->r = puissance(c->x, c->n);
	return NULL;
}

int main(void)
{
	pthread_t t;
	g_x = 2; g_n = 10;
	pthread_create(&t, NULL, p1, NULL);
	pthread_join(t, NULL);
	printf("%g\n", g_r);

	struct entree e = { 2, 10 };
	void *res;
	pthread_create(&t, NULL, p2, &e);
	pthread_join(t, &res);
	printf("%g\n", *(double *) res);
	free(res);

	struct calcul c = { 2, 10, 0 };
	pthread_create(&t, NULL, p3, &c);
	pthread_join(t, NULL);
	printf("%g\n", c.r);
	return 0;
}
