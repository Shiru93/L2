#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

void tache(const char *nom, int duree)
{
	printf("début %s\n", nom);
	sleep(duree);
	printf("fin   %s\n", nom);
}

/* Version séquentielle : 10 secondes. */
int main(void)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	tache("griller le pain", 2);
	tache("chauffer l'eau", 3);
	tache("infuser le thé", 2);   /* après l'eau */
	tache("beurrer le pain", 1);  /* après le pain */
	tache("presser l'orange", 1);
	tache("servir", 1);           /* après tout le reste */
	return 0;
}
