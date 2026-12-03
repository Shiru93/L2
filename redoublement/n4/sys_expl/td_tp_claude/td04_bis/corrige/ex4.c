/* Graphe : M -> {T, D} ; T -> R ; {D, R} -> F ; S indépendant de tout sauf F. */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

sem_t m_fini, r_fini;

void tache(const char *nom, int d) { sleep(d); printf("%s\n", nom); }

void *fil_r(void *arg) /* T puis R */
{
	sem_wait(&m_fini);
	tache("T", 1);
	tache("R", 2);
	sem_post(&r_fini);
	return arg;
}
void *fil_s(void *arg)
{
	tache("S", 3);
	return arg;
}

int main(void)
{
	pthread_t r, s;
	setvbuf(stdout, NULL, _IOLBF, 0);
	sem_init(&m_fini, 0, 0);
	sem_init(&r_fini, 0, 0);
	pthread_create(&r, NULL, fil_r, NULL);
	pthread_create(&s, NULL, fil_s, NULL);
	tache("M", 1);
	sem_post(&m_fini);
	tache("D", 2);
	sem_wait(&r_fini);
	pthread_join(s, NULL);
	tache("F", 1);
	pthread_join(r, NULL);
	sem_destroy(&m_fini);
	sem_destroy(&r_fini);
	return 0;
}
