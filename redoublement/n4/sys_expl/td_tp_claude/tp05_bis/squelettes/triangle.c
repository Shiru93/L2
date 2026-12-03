/* Automate cellulaire : une cellule vit à l'étape suivante si exactement UNE
 * de ses deux voisines vit maintenant. Version séquentielle. */
#include <stdio.h>

#define L 64
#define ETAPES 32

int ecrans[2][L];
int (*courant)[L] = &ecrans[0];
int (*suivant)[L] = &ecrans[1];

void calculer(int debut, int fin)
{
	for (int i = debut; i < fin; ++i)
		(*suivant)[i] = (*courant)[(i + L - 1) % L]
				!= (*courant)[(i + 1) % L];
}

void afficher(void)
{
	for (int i = 0; i < L; ++i)
		putchar((*courant)[i] ? '*' : ' ');
	putchar('\n');
}

void echanger(void)
{
	int (*t)[L] = courant;
	courant = suivant;
	suivant = t;
}

int main(void)
{
	(*courant)[L / 2] = 1;
	afficher();
	for (int e = 0; e < ETAPES; ++e) {
		calculer(0, L);
		echanger();
		afficher();
	}
	return 0;
}
