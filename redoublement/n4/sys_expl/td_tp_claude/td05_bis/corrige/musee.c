/* gcc -DPRIO_AGENT : question 3. Dates en dixièmes de seconde. */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int nb_visiteurs = 0;
pthread_mutex_t maj = PTHREAD_MUTEX_INITIALIZER;
sem_t salle_vide, tourniquet; /* 1 et 1 */
struct timespec t0;

void note(const char *quoi, int id)
{
	struct timespec t;
	clock_gettime(CLOCK_MONOTONIC, &t);
	double d = (t.tv_sec - t0.tv_sec) + (t.tv_nsec - t0.tv_nsec) * 1e-9;
	printf("t=%2.0f %s %d\n", d * 10, quoi, id);
}
void unites(int n) { usleep(n * 100000); }

void *visiteur(void *arg)
{
	int date = *(int *) arg;
	unites(date);
#ifdef PRIO_AGENT
	sem_wait(&tourniquet);
	sem_post(&tourniquet);
#endif
	pthread_mutex_lock(&maj);
	if (nb_visiteurs == 0)
		sem_wait(&salle_vide);
	++nb_visiteurs;
	pthread_mutex_unlock(&maj);
	note("début visite du visiteur arrivé à", date);
	unites(3);
	pthread_mutex_lock(&maj);
	if (--nb_visiteurs == 0)
		sem_post(&salle_vide);
	pthread_mutex_unlock(&maj);
	return NULL;
}

void *agent(void *arg)
{
	int date = *(int *) arg;
	unites(date);
#ifdef PRIO_AGENT
	sem_wait(&tourniquet);
#endif
	sem_wait(&salle_vide);
	note("début nettoyage de l'agent arrivé à", date);
	unites(4);
	sem_post(&salle_vide);
#ifdef PRIO_AGENT
	sem_post(&tourniquet);
#endif
	return NULL;
}

int main(void)
{
	pthread_t v[3], a;
	int dates[3] = { 0, 2, 4 }, da = 1;
	setvbuf(stdout, NULL, _IOLBF, 0);
	sem_init(&salle_vide, 0, 1);
	sem_init(&tourniquet, 0, 1);
	clock_gettime(CLOCK_MONOTONIC, &t0);
	for (int i = 0; i < 3; ++i)
		pthread_create(&v[i], NULL, visiteur, &dates[i]);
	pthread_create(&a, NULL, agent, &da);
	for (int i = 0; i < 3; ++i)
		pthread_join(v[i], NULL);
	pthread_join(a, NULL);
	sem_destroy(&salle_vide);
	sem_destroy(&tourniquet);
	return 0;
}
