#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void *modifier(void *arg)
{
	int *p = arg;
	*p = 42;
	return NULL;
}

int main(void)
{
	int x = 1;
	if (fork() == 0) {
		modifier(&x);
		exit(0);
	}
	wait(NULL);
	printf("après un processus : %d\n", x);

	pthread_t t;
	if (pthread_create(&t, NULL, modifier, &x) != 0) {
		fprintf(stderr, "pthread_create\n");
		return 1;
	}
	pthread_join(t, NULL);
	printf("après un thread    : %d\n", x);
	return 0;
}
