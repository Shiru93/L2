#include <pthread.h>
#include <stdio.h>

#define N 1000

int incremente_moi = 0;
pthread_mutex_t verrou;

void *bosser(void *arg)
{
	for (int i = 0; i < N; ++i) {
		pthread_mutex_lock(&verrou);
		++incremente_moi;
		pthread_mutex_unlock(&verrou);
	}
	return arg;
}

int main(void)
{
	pthread_t th[N];
	pthread_mutex_init(&verrou, NULL);
	for (int i = 0; i < N; ++i)
		pthread_create(&th[i], NULL, bosser, NULL);
	for (int i = 0; i < N; ++i)
		pthread_join(th[i], NULL);
	pthread_mutex_destroy(&verrou);
	printf("%d\n", incremente_moi);
	return 0;
}
