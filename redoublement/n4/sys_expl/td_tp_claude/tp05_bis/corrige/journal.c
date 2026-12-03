#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define NB_REDACTEURS 3

const char *depeches[] = { "un chat traverse la place", "pluie attendue demain",
	"le train de midi est en avance", "match nul au stade",
	"la mairie repeint son portail", "rien d'autre a signaler", NULL };
int prochaine = 0;
pthread_mutex_t verrou_indice, verrou_affichage;

/* Prend la prochaine dépêche : LIRE, TESTER et AVANCER en une seule section. */
const char *prendre(void)
{
	pthread_mutex_lock(&verrou_indice);
	const char *d = depeches[prochaine];
	if (d != NULL)
		++prochaine;
	pthread_mutex_unlock(&verrou_indice);
	return d;
}

void *redacteur(void *arg)
{
	int id = *(int *) arg;
	const char *d;
	while ((d = prendre()) != NULL) {
		usleep(1000);
		pthread_mutex_lock(&verrou_affichage);
		printf("[%d] ", id);
		for (; *d != '\0'; ++d) {
			putchar(*d);
			usleep(500);
		}
		putchar('\n');
		pthread_mutex_unlock(&verrou_affichage);
	}
	return NULL;
}

int main(void)
{
	pthread_t t[NB_REDACTEURS];
	int ids[NB_REDACTEURS];
	setvbuf(stdout, NULL, _IONBF, 0);
	pthread_mutex_init(&verrou_indice, NULL);
	pthread_mutex_init(&verrou_affichage, NULL);
	for (int i = 0; i < NB_REDACTEURS; ++i) {
		ids[i] = i;
		pthread_create(&t[i], NULL, redacteur, &ids[i]);
	}
	for (int i = 0; i < NB_REDACTEURS; ++i)
		pthread_join(t[i], NULL);
	pthread_mutex_destroy(&verrou_indice);
	pthread_mutex_destroy(&verrou_affichage);
	return 0;
}
