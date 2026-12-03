#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define N 10

void hesiter(void) { usleep(rand() % 20000); }

void *question(void *arg)
{
	for (int i = 0; i < N; ++i) {
		hesiter();
		printf("question %d ?\n", i);
	}
	return arg;
}

void *reponse(void *arg)
{
	for (int i = 0; i < N; ++i) {
		hesiter();
		printf("réponse %d !\n", i);
	}
	return arg;
}

int main(void)
{
	pthread_t q, r;
	pthread_create(&q, NULL, question, NULL);
	pthread_create(&r, NULL, reponse, NULL);
	pthread_join(q, NULL);
	pthread_join(r, NULL);
	return 0;
}
