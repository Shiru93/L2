#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

sem_t a_fini, b_fini;

void boulot(int n) { for (volatile int i = 0; i < n; ++i) ; }

void *fa(void *arg)
{
	boulot(100000);
	printf("A\n");
	sem_post(&a_fini);
	return arg;
}
void *fb(void *arg)
{
	boulot(100000);
	printf("B\n");
	sem_post(&b_fini);
	return arg;
}
void *fc(void *arg)
{
	boulot(100000);    /* en parallèle de A et B */
	sem_wait(&a_fini); /* l'ordre de ces deux wait est sans importance */
	sem_wait(&b_fini);
	printf("C\n");
	return arg;
}

int main(void)
{
	void *(*f[3])(void *) = { fa, fb, fc };
	pthread_t t[3];
	sem_init(&a_fini, 0, 0);
	sem_init(&b_fini, 0, 0);
	for (int i = 0; i < 3; ++i)
		pthread_create(&t[i], NULL, f[i], NULL);
	for (int i = 0; i < 3; ++i)
		pthread_join(t[i], NULL);
	sem_destroy(&a_fini);
	sem_destroy(&b_fini);
	return 0;
}
