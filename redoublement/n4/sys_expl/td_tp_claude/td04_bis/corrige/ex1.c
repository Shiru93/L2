/* gcc -DX=.. -DY=.. : questions 1 à 4 */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#ifndef X
#define X 1
#endif
#ifndef Y
#define Y 0
#endif
sem_t a, b;
void *ping(void *arg)
{
	for (int i = 0; i < 2; ++i) {
		sem_wait(&a);
		printf("ping\n");
		sem_post(&b);
	}
	return arg;
}
void *pong(void *arg)
{
	for (int i = 0; i < 2; ++i) {
		sem_wait(&b);
		printf("pong\n");
		sem_post(&a);
	}
	return arg;
}
int main(void)
{
	pthread_t t1, t2;
	sem_init(&a, 0, X);
	sem_init(&b, 0, Y);
	pthread_create(&t1, NULL, ping, NULL);
	pthread_create(&t2, NULL, pong, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	sem_destroy(&a);
	sem_destroy(&b);
	return 0;
}
