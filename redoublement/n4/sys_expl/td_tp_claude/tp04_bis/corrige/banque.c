#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

#define TOURS 1000000

struct banque {
	long a, b;
	sem_t verrou; /* initialisé à 1 */
};

void *a_vers_b(void *arg)
{
	struct banque *bq = arg;
	for (int i = 0; i < TOURS; ++i) {
		sem_wait(&bq->verrou);
		--bq->a; /* un virement = UNE section critique */
		++bq->b;
		sem_post(&bq->verrou);
	}
	return NULL;
}

void *b_vers_a(void *arg)
{
	struct banque *bq = arg;
	for (int i = 0; i < TOURS; ++i) {
		sem_wait(&bq->verrou);
		--bq->b;
		++bq->a;
		sem_post(&bq->verrou);
	}
	return NULL;
}

int main(void)
{
	struct banque bq = { .a = 1000, .b = 1000 };
	pthread_t t1, t2;
	sem_init(&bq.verrou, 0, 1);
	pthread_create(&t1, NULL, a_vers_b, &bq);
	pthread_create(&t2, NULL, b_vers_a, &bq);
	pthread_join(t1, NULL);
	pthread_join(t2, NULL);
	sem_destroy(&bq.verrou);
	printf("a = %ld, b = %ld, total = %ld\n", bq.a, bq.b, bq.a + bq.b);
	return 0;
}
