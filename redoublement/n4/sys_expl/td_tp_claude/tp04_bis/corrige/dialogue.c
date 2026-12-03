#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N 10

void hesiter(void) { usleep(rand() % 20000); }

/* sem[0] : « on peut poser une question » (1 au départ)
 * sem[1] : « une question attend sa réponse » (0 au départ) */
void *question(void *arg)
{
	sem_t *sem = arg;
	for (int i = 0; i < N; ++i) {
		hesiter();
		sem_wait(&sem[0]);
		printf("question %d ?\n", i);
		sem_post(&sem[1]);
	}
	return NULL;
}

void *reponse(void *arg)
{
	sem_t *sem = arg;
	for (int i = 0; i < N; ++i) {
		hesiter();
		sem_wait(&sem[1]);
		printf("réponse %d !\n", i);
		sem_post(&sem[0]);
	}
	return NULL;
}

int main(void)
{
	pthread_t q, r;
	sem_t sem[2];
	sem_init(&sem[0], 0, 1);
	sem_init(&sem[1], 0, 0);
	pthread_create(&q, NULL, question, sem);
	pthread_create(&r, NULL, reponse, sem);
	pthread_join(q, NULL);
	pthread_join(r, NULL);
	sem_destroy(&sem[0]);
	sem_destroy(&sem[1]);
	return 0;
}
