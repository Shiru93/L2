#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>

#define CAP 4
#define NB_USINES 3
#define NB_EMBALLEURS 2
#define PAR_USINE 1000
#define FIN -1

int tapis[CAP];
int tete = 0, queue = 0;
sem_t libres, pleines;                         /* CAP et 0 */
pthread_mutex_t verrou_tete, verrou_queue;     /* un par extrémité */

void deposer(int colis)
{
	sem_wait(&libres);                     /* attendre AVANT de verrouiller */
	pthread_mutex_lock(&verrou_queue);
	tapis[queue] = colis;
	queue = (queue + 1) % CAP;
	sem_post(&pleines);                    /* dans le verrou : le k-ième post suit le k-ième dépôt */
	pthread_mutex_unlock(&verrou_queue);
}

int prendre(void)
{
	sem_wait(&pleines);
	pthread_mutex_lock(&verrou_tete);
	int c = tapis[tete];
	tete = (tete + 1) % CAP;
	sem_post(&libres);                     /* même raison */
	pthread_mutex_unlock(&verrou_tete);
	return c;
}

void *usine(void *arg)
{
	for (int i = 0; i < PAR_USINE; ++i)
		deposer(1);
	return arg;
}

void *emballeur(void *arg)
{
	long *n = malloc(sizeof(long));
	(void) arg;
	if (n == NULL) {
		perror("malloc");
		exit(1);
	}
	*n = 0;
	while (prendre() != FIN)
		++*n;
	return n;
}

int main(void)
{
	pthread_t u[NB_USINES], e[NB_EMBALLEURS];
	long total = 0;
	sem_init(&libres, 0, CAP);
	sem_init(&pleines, 0, 0);
	pthread_mutex_init(&verrou_tete, NULL);
	pthread_mutex_init(&verrou_queue, NULL);
	for (int i = 0; i < NB_EMBALLEURS; ++i)
		pthread_create(&e[i], NULL, emballeur, NULL);
	for (int i = 0; i < NB_USINES; ++i)
		pthread_create(&u[i], NULL, usine, NULL);
	for (int i = 0; i < NB_USINES; ++i)
		pthread_join(u[i], NULL);
	for (int i = 0; i < NB_EMBALLEURS; ++i)
		deposer(FIN);
	for (int i = 0; i < NB_EMBALLEURS; ++i) {
		void *r;
		pthread_join(e[i], &r);
		total += *(long *) r;
		free(r);
	}
	printf("%ld colis\n", total);
	pthread_mutex_destroy(&verrou_tete);
	pthread_mutex_destroy(&verrou_queue);
	sem_destroy(&libres);
	sem_destroy(&pleines);
	return 0;
}
