#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N 6

int en_place = 0;
pthread_mutex_t verrou;
sem_t depart; /* 0 */

void *coureur(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 50000);
	pthread_mutex_lock(&verrou);
	printf("%d est en place\n", id);
	if (++en_place == N)
		sem_post(&depart);
	pthread_mutex_unlock(&verrou);

	sem_wait(&depart); /* chacun passe... */
	sem_post(&depart); /* ... et tient la porte au suivant */
	printf("%d s'élance\n", id);
	return NULL;
}

int main(void)
{
	pthread_t t[N];
	int ids[N];
	pthread_mutex_init(&verrou, NULL);
	sem_init(&depart, 0, 0);
	for (int i = 0; i < N; ++i) {
		ids[i] = i;
		pthread_create(&t[i], NULL, coureur, &ids[i]);
	}
	for (int i = 0; i < N; ++i)
		pthread_join(t[i], NULL);
	pthread_mutex_destroy(&verrou);
	sem_destroy(&depart);
	return 0;
}
