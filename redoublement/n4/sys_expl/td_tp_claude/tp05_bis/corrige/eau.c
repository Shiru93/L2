#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NB_MOLECULES 5

sem_t h_dispo;     /* 0 : hydrogènes arrivés, pas encore pris */
sem_t h_accepte;   /* 0 : autorisations de se lier */
sem_t h_lie;       /* 0 : liaisons faites */
pthread_mutex_t un_o; /* un seul oxygène assemble à la fois */

void *hydrogene(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 20000);
	sem_post(&h_dispo);
	sem_wait(&h_accepte);
	printf("H%d se lie\n", id);
	sem_post(&h_lie);
	return NULL;
}

void *oxygene(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 20000);
	/* Tenir le mutex en dormant est sans danger ici : aucun hydrogène n'en a
	 * besoin. Sans lui, deux O pourraient prendre un H chacun et attendre. */
	pthread_mutex_lock(&un_o);
	sem_wait(&h_dispo);
	sem_wait(&h_dispo);
	sem_post(&h_accepte);
	sem_post(&h_accepte);
	sem_wait(&h_lie);
	sem_wait(&h_lie);
	printf("O%d forme une molécule\n", id);
	pthread_mutex_unlock(&un_o);
	return NULL;
}

int main(void)
{
	pthread_t h[2 * NB_MOLECULES], o[NB_MOLECULES];
	int ids[2 * NB_MOLECULES];
	sem_init(&h_dispo, 0, 0);
	sem_init(&h_accepte, 0, 0);
	sem_init(&h_lie, 0, 0);
	pthread_mutex_init(&un_o, NULL);
	for (int i = 0; i < 2 * NB_MOLECULES; ++i) {
		ids[i] = i;
		pthread_create(&h[i], NULL, hydrogene, &ids[i]);
	}
	for (int i = 0; i < NB_MOLECULES; ++i)
		pthread_create(&o[i], NULL, oxygene, &ids[i]);
	for (int i = 0; i < 2 * NB_MOLECULES; ++i)
		pthread_join(h[i], NULL);
	for (int i = 0; i < NB_MOLECULES; ++i)
		pthread_join(o[i], NULL);
	sem_destroy(&h_dispo);
	sem_destroy(&h_accepte);
	sem_destroy(&h_lie);
	pthread_mutex_destroy(&un_o);
	return 0;
}
