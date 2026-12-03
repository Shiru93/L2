#include <stdio.h>
#include <unistd.h>

void tache(const char *nom, int duree)
{
	sleep(duree);
	printf("%s terminé\n", nom);
}

/* Version séquentielle : 11 secondes. Dépendances : voir le sujet. */
int main(void)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	tache("plan", 1);
	tache("murs", 3);
	tache("jardin", 2);
	tache("toit", 1);
	tache("électricité", 2);
	tache("peinture", 1);
	tache("visite", 1);
	return 0;
}
