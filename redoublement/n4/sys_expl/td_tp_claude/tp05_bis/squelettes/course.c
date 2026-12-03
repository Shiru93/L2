#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N 6

void *coureur(void *arg)
{
	int id = *(int *) arg;
	usleep(rand() % 50000);
	printf("%d est en place\n", id);
	printf("%d s'élance\n", id);
	return NULL;
}

int main(void)
{
	pthread_t t[N];
	int ids[N];
	for (int i = 0; i < N; ++i) {
		ids[i] = i;
		pthread_create(&t[i], NULL, coureur, &ids[i]);
	}
	for (int i = 0; i < N; ++i)
		pthread_join(t[i], NULL);
	return 0;
}
