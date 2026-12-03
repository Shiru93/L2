#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

#define NB_REDACTEURS 3

const char *depeches[] = { "un chat traverse la place", "pluie attendue demain",
	"le train de midi est en avance", "match nul au stade",
	"la mairie repeint son portail", "rien d'autre a signaler", NULL };
int prochaine = 0;

void *redacteur(void *arg)
{
	int id = *(int *) arg;
	while (depeches[prochaine] != NULL) {
		const char *d = depeches[prochaine];
		usleep(1000);
		++prochaine;
		printf("[%d] ", id);
		for (; *d != '\0'; ++d) {
			putchar(*d);
			usleep(500);
		}
		putchar('\n');
	}
	return NULL;
}

int main(void)
{
	pthread_t t[NB_REDACTEURS];
	int ids[NB_REDACTEURS];
	setvbuf(stdout, NULL, _IONBF, 0);
	for (int i = 0; i < NB_REDACTEURS; ++i) {
		ids[i] = i;
		pthread_create(&t[i], NULL, redacteur, &ids[i]);
	}
	for (int i = 0; i < NB_REDACTEURS; ++i)
		pthread_join(t[i], NULL);
	return 0;
}
