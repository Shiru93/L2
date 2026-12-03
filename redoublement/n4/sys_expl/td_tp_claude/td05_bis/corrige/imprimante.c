#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define CAP 3
#define NB_EMP 4
#define PAR_EMP 5

int bac[CAP], tete = 0, queue = 0;
sem_t libres, documents;      /* CAP et 0 */
pthread_mutex_t verrou_queue; /* plusieurs employés, une seule imprimante */

void *employe(void *arg)
{
	int id = *(int *) arg;
	for (int i = 0; i < PAR_EMP; ++i) {
		int doc = 100 * id + i; /* rédiger : hors section critique */
		sem_wait(&libres);
		pthread_mutex_lock(&verrou_queue);
		bac[queue] = doc;
		queue = (queue + 1) % CAP;
		sem_post(&documents);
		pthread_mutex_unlock(&verrou_queue);
	}
	return NULL;
}

void *imprimante(void *arg)
{
	(void) arg;
	for (;;) {
		sem_wait(&documents);
		int doc = bac[tete]; /* tete : utilisée par elle seule */
		tete = (tete + 1) % CAP;
		sem_post(&libres);
		if (doc < 0)
			return NULL;
		printf("%d\n", doc);
	}
}

int main(void)
{
	pthread_t e[NB_EMP], imp;
	int ids[NB_EMP];
	sem_init(&libres, 0, CAP);
	sem_init(&documents, 0, 0);
	pthread_mutex_init(&verrou_queue, NULL);
	pthread_create(&imp, NULL, imprimante, NULL);
	for (int i = 0; i < NB_EMP; ++i) {
		ids[i] = i;
		pthread_create(&e[i], NULL, employe, &ids[i]);
	}
	for (int i = 0; i < NB_EMP; ++i)
		pthread_join(e[i], NULL);
	/* plus aucun employé : on dépose le document d'arrêt */
	sem_wait(&libres);
	bac[queue] = -1;
	sem_post(&documents);
	pthread_join(imp, NULL);
	pthread_mutex_destroy(&verrou_queue);
	sem_destroy(&libres);
	sem_destroy(&documents);
	return 0;
}
