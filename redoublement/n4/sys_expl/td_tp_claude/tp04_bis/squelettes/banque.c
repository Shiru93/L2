#include <pthread.h>
#include <stdio.h>

#define TOURS 1000000

long compte_a = 1000, compte_b = 1000;

void *a_vers_b(void *arg)
{
	for (int i = 0; i < TOURS; ++i) {
		--compte_a;
		++compte_b;
	}
	return arg;
}

void *b_vers_a(void *arg)
{
	for (int i = 0; i < TOURS; ++i) {
		--compte_b;
		++compte_a;
	}
	return arg;
}

int main(void)
{
	pthread_t t1, t2;
	pthread_create(&t1, NULL, a_vers_b, NULL);
	pthread_create(&t2, NULL, b_vers_a, NULL);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	printf("a = %ld, b = %ld, total = %ld\n",
	       compte_a, compte_b, compte_a + compte_b);
	return 0;
}
