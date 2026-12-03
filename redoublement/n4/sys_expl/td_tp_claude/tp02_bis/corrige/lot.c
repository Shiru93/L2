#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 64

void lancer(char *ligne)
{
	char *args[MAX_ARGS + 1];
	int n = 0;
	for (char *m = strtok(ligne, " \t\n"); m != NULL && n < MAX_ARGS;
	     m = strtok(NULL, " \t\n"))
		args[n++] = m;
	args[n] = NULL;
	if (n == 0)
		_exit(0);
	execvp(args[0], args);
	perror(args[0]);
	_exit(127); /* _exit : ne pas toucher au FILE* partagé avec le parent */
}

/* lot K fichier : une commande par ligne, au plus K en même temps */
int main(int argc, char *argv[])
{
	int K, en_cours = 0, echecs = 0, st;
	char ligne[1024];
	if (argc != 3 || sscanf(argv[1], "%d", &K) != 1 || K < 1) {
		fprintf(stderr, "Usage: %s K fichier\n", argv[0]);
		return 2;
	}
	FILE *f = fopen(argv[2], "r");
	if (f == NULL) {
		perror(argv[2]);
		return 2;
	}
	while (fgets(ligne, sizeof(ligne), f) != NULL) {
		if (ligne[strspn(ligne, " \t\n")] == '\0')
			continue;
		if (en_cours == K) { /* plus de place : en attendre un */
			wait(&st);
			echecs += !(WIFEXITED(st) && WEXITSTATUS(st) == 0);
			--en_cours;
		}
		switch (fork()) {
		case -1:
			perror("fork");
			return 2;
		case 0:
			lancer(ligne);
		}
		++en_cours;
	}
	fclose(f);
	while (wait(&st) != -1)
		echecs += !(WIFEXITED(st) && WEXITSTATUS(st) == 0);
	fprintf(stderr, "%d échec(s)\n", echecs);
	return echecs > 0;
}
