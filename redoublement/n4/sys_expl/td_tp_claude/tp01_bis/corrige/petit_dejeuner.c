#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void tache(const char *nom, int duree)
{
	printf("début %s\n", nom);
	sleep(duree);
	printf("fin   %s\n", nom);
}

pid_t creer(void)
{
	pid_t p = fork();
	if (p < 0) {
		perror("fork");
		exit(1);
	}
	return p;
}

/* Chemin le plus long : eau (3) + thé (2) + servir (1) = 6 s. */
int main(void)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	if (creer() == 0) {
		tache("griller le pain", 2);
		tache("beurrer le pain", 1);
		tache("presser l'orange", 1);
		return 0;
	}
	tache("chauffer l'eau", 3); /* le parent travaille aussi */
	tache("infuser le thé", 2);
	wait(NULL);
	tache("servir", 1);
	return 0;
}
