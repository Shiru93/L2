/* Producteurs et consommateurs sur une pile bornée (CM5). */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define MAX 10
#define TOURS 1000

int pile[MAX], hauteur = 0;
long somme = 0;
sem_t places, choses;        /* MAX et 0 */
pthread_mutex_t maj_pile;

void *producteur(void *arg)
{
	for (int i = 1; i <= TOURS; ++i) {
		sem_wait(&places);
		pthread_mutex_lock(&maj_pile);
		pile[hauteur++] = i;
		pthread_mutex_unlock(&maj_pile);
		sem_post(&choses);
	}
	return arg;
}

void *consommateur(void *arg)
{
	for (int i = 1; i <= TOURS; ++i) {
		sem_wait(&choses);
		pthread_mutex_lock(&maj_pile);
		int x = pile[--hauteur];
		somme += x;
		pthread_mutex_unlock(&maj_pile);
		sem_post(&places);
	}
	return arg;
}

int main(void)
{
	pthread_t p[2], c[2];
	sem_init(&places, 0, MAX);
	sem_init(&choses, 0, 0);
	pthread_mutex_init(&maj_pile, NULL);
	for (int i = 0; i < 2; ++i) {
		pthread_create(&p[i], NULL, producteur, NULL);
		pthread_create(&c[i], NULL, consommateur, NULL);
	}
	for (int i = 0; i < 2; ++i) {
		pthread_join(p[i], NULL);
		pthread_join(c[i], NULL);
	}
	printf("somme %ld, hauteur %d\n", somme, hauteur);
	pthread_mutex_destroy(&maj_pile);
	sem_destroy(&places);
	sem_destroy(&choses);
	return 0;
}
