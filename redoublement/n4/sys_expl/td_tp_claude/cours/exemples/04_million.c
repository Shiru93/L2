/* FAUX exprès : course sur incremente_moi. */
#include <pthread.h>
#include <stdio.h>

#define N 10
#define TOURS 100000

int incremente_moi = 0;

void *bosser(void *arg)
{
	for (int i = 0; i < TOURS; ++i)
		++incremente_moi;
	return arg;
}

int main(void)
{
	pthread_t th[N];
	for (int i = 0; i < N; ++i)
		pthread_create(&th[i], NULL, bosser, NULL);
	for (int i = 0; i < N; ++i)
		pthread_join(th[i], NULL);
	printf("%d\n", incremente_moi);
	return 0;
}
