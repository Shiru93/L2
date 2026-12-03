/* Atomes non synchronisés. Voir le sujet. */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NB_MOLECULES 5

void *hydrogene(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 20000);
	printf("H%d se lie\n", id);
	return NULL;
}

void *oxygene(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 20000);
	printf("O%d forme une molécule\n", id);
	return NULL;
}

int main(void)
{
	pthread_t h[2 * NB_MOLECULES], o[NB_MOLECULES];
	int ids[2 * NB_MOLECULES];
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
	return 0;
}
