#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

void tache(const char *nom, int duree)
{
	sleep(duree);
	printf("%s terminé\n", nom);
}

struct sems {
	sem_t plan, murs, toit; /* 0 : « cette tâche est finie » */
};

/* jamais plus de deux tâches à la fois : un seul thread en plus suffit */
void *equipe(void *arg)
{
	struct sems *s = arg;
	sem_wait(&s->plan);
	tache("jardin", 2);       /* pendant les murs */
	sem_wait(&s->murs);
	tache("électricité", 2);  /* pendant le toit */
	sem_wait(&s->toit);
	tache("peinture", 1);
	return NULL;
}

int main(void)
{
	struct sems s;
	pthread_t t;
	setvbuf(stdout, NULL, _IOLBF, 0);
	sem_init(&s.plan, 0, 0);
	sem_init(&s.murs, 0, 0);
	sem_init(&s.toit, 0, 0);
	if (pthread_create(&t, NULL, equipe, &s) != 0) {
		fprintf(stderr, "pthread_create\n");
		return 1;
	}
	tache("plan", 1);
	sem_post(&s.plan);
	tache("murs", 3);
	sem_post(&s.murs);
	tache("toit", 1);
	sem_post(&s.toit);
	pthread_join(t, NULL);
	tache("visite", 1);
	sem_destroy(&s.plan);
	sem_destroy(&s.murs);
	sem_destroy(&s.toit);
	return 0;
}
