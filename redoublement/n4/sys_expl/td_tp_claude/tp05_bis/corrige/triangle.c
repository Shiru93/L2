#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define L 64
#define ETAPES 32
#define N 4 /* nombre de threads */

int ecrans[2][L];
int (*courant)[L] = &ecrans[0];
int (*suivant)[L] = &ecrans[1];

int compteur = 0;
pthread_mutex_t verrou;
sem_t entree, sortie; /* 0 et 0 : les deux portillons */

void calculer(int debut, int fin)
{
	for (int i = debut; i < fin; ++i)
		(*suivant)[i] = (*courant)[(i + L - 1) % L]
				!= (*courant)[(i + 1) % L];
}

void afficher(void)
{
	for (int i = 0; i < L; ++i)
		putchar((*courant)[i] ? '*' : ' ');
	putchar('\n');
}

void echanger(void)
{
	int (*t)[L] = courant;
	courant = suivant;
	suivant = t;
}

/* Barrière réutilisable ; le dernier arrivé échange et affiche, seul. */
void barriere(void)
{
	pthread_mutex_lock(&verrou);
	if (++compteur == N) {
		echanger();
		afficher();
		for (int i = 0; i < N; ++i)
			sem_post(&entree);
	}
	pthread_mutex_unlock(&verrou);
	sem_wait(&entree);

	pthread_mutex_lock(&verrou);
	if (--compteur == 0)
		for (int i = 0; i < N; ++i)
			sem_post(&sortie);
	pthread_mutex_unlock(&verrou);
	sem_wait(&sortie); /* sans ce portillon, un thread rapide pourrait
			    * refaire un tour et voler un jeton « entree » */
}

void *ouvrier(void *arg)
{
	int d = *(int *) arg;
	for (int e = 0; e < ETAPES; ++e) {
		calculer(d * L / N, (d + 1) * L / N);
		barriere();
	}
	return NULL;
}

int main(void)
{
	pthread_t t[N];
	int ids[N];
	pthread_mutex_init(&verrou, NULL);
	sem_init(&entree, 0, 0);
	sem_init(&sortie, 0, 0);
	(*courant)[L / 2] = 1;
	afficher();
	for (int i = 0; i < N; ++i) {
		ids[i] = i;
		pthread_create(&t[i], NULL, ouvrier, &ids[i]);
	}
	for (int i = 0; i < N; ++i)
		pthread_join(t[i], NULL);
	pthread_mutex_destroy(&verrou);
	sem_destroy(&entree);
	sem_destroy(&sortie);
	return 0;
}
