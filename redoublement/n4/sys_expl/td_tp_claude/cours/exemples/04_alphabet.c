/* Alice produit A à Z, Bob affiche : deux sémaphores (CM4). */
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>

char res;
int fini = 0;

void *alice(void *arg)
{
	sem_t *s = arg;
	for (char c = 'A'; c <= 'Z'; ++c) {
		sem_wait(s + 1);     /* Bob a-t-il utilisé la précédente ? */
		res = c;
		if (c == 'Z')
			fini = 1;
		sem_post(s);         /* une nouvelle lettre est prête */
	}
	return NULL;
}

void *bob(void *arg)
{
	sem_t *s = arg;
	for (;;) {
		sem_wait(s);
		putchar(res);
		if (fini)
			break;
		sem_post(s + 1);
	}
	putchar('\n');
	return NULL;
}

int main(void)
{
	pthread_t a, b;
	sem_t s[2];
	sem_init(s, 0, 0);       /* rien de produit */
	sem_init(s + 1, 0, 1);   /* Bob est prêt */
	pthread_create(&a, NULL, alice, s);
	pthread_create(&b, NULL, bob, s);
	pthread_join(a, NULL);
	pthread_join(b, NULL);
	sem_destroy(s);
	sem_destroy(s + 1);
	return 0;
}
