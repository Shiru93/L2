#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

void *f(void *arg)
{
	int *tab = arg;                    /* 1. retrouver le vrai type */
	int *resu = malloc(sizeof(int));   /* 2. un résultat qui survit */
	if (resu == NULL) {
		perror("malloc");
		exit(1);
	}
	*resu = tab[0] + tab[1];
	return resu;                       /* 3. rendre son adresse */
}

int main(void)
{
	int tab[2] = { 33, 78 };
	pthread_t t;
	void *ret;
	if (pthread_create(&t, NULL, f, tab) != 0) {
		fprintf(stderr, "pthread_create\n");
		return 1;
	}
	pthread_join(t, &ret);             /* 4. récupérer l'adresse */
	printf("%d\n", *(int *) ret);
	free(ret);                         /* 5. libérer */
	return 0;
}
