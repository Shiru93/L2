#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define PLACES 4
#define NB 12

int en_attente = 0;
pthread_mutex_t verrou = PTHREAD_MUTEX_INITIALIZER;
sem_t depart; /* 0 */

void *skieur(void *arg)
{
	usleep(rand() % 10000);
	pthread_mutex_lock(&verrou);
	if (++en_attente == PLACES) {
		en_attente = 0;
		printf("départ !\n");
		for (int i = 0; i < PLACES - 1; ++i)
			sem_post(&depart);
		pthread_mutex_unlock(&verrou);
	} else {
		pthread_mutex_unlock(&verrou); /* AVANT de s'endormir */
		sem_wait(&depart);
	}
	printf("glisse\n");
	return arg;
}

int main(void)
{
	pthread_t t[NB];
	sem_init(&depart, 0, 0);
	for (int i = 0; i < NB; ++i)
		pthread_create(&t[i], NULL, skieur, NULL);
	for (int i = 0; i < NB; ++i)
		pthread_join(t[i], NULL);
	sem_destroy(&depart);
	return 0;
}
