/* Un tapis roulant de CAP cases entre des usines et des emballeurs.
 * Version non synchronisée : elle plante, perd ou double des colis. */
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define CAP 4
#define NB_USINES 3
#define NB_EMBALLEURS 2
#define PAR_USINE 1000
#define FIN -1

int tapis[CAP];
int tete = 0, queue = 0;

void deposer(int colis)
{
	tapis[queue] = colis;
	queue = (queue + 1) % CAP;
}

int prendre(void)
{
	int c = tapis[tete];
	tete = (tete + 1) % CAP;
	return c;
}

void *usine(void *arg)
{
	for (int i = 0; i < PAR_USINE; ++i)
		deposer(1);
	return arg;
}

/* Retourne (sur le tas) le nombre de colis emballés. */
void *emballeur(void *arg)
{
	long *n = malloc(sizeof(long));
	(void) arg;
	*n = 0;
	while (prendre() != FIN)
		++*n;
	return n;
}

int main(void)
{
	/* À écrire : créer les threads, attendre les usines, envoyer FIN à
	 * CHAQUE emballeur, les attendre, afficher le total (3000 attendu). */
	(void) usine;
	(void) emballeur;
	return 0;
}
