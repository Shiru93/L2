/* relie cmd1 a b -- cmd2 c -- cmd3   équivaut à   cmd1 a b | cmd2 c | cmd3 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void die(const char *m) { perror(m); exit(1); }

int main(int argc, char *argv[])
{
	int entree = 0; /* d'où lit la commande courante */
	pid_t dernier = -1;
	if (argc < 2) {
		fprintf(stderr, "Usage: %s cmd1 [-- cmd2]...\n", argv[0]);
		return 2;
	}
	for (int d = 1; d < argc;) {
		int f = d;
		while (f < argc && strcmp(argv[f], "--") != 0)
			++f;
		int derniere = f == argc, t[2];
		if (f == d || f == argc - 1) {
			fprintf(stderr, "commande vide\n");
			return 2;
		}
		argv[f] = NULL;
		if (!derniere && pipe(t) < 0)
			die("pipe");
		pid_t p = fork();
		if (p < 0)
			die("fork");
		if (p == 0) {
			if (entree != 0) {
				dup2(entree, 0);
				close(entree);
			}
			if (!derniere) {
				dup2(t[1], 1);
				close(t[0]);
				close(t[1]);
			}
			execvp(argv[d], argv + d);
			perror(argv[d]);
			_exit(127);
		}
		if (entree != 0)
			close(entree);
		if (!derniere) {
			close(t[1]);
			entree = t[0];
		}
		dernier = p;
		d = f + 1;
	}
	int st, statut = 0;
	pid_t p;
	while ((p = wait(&st)) != -1)
		if (p == dernier) /* comme le shell : statut de la dernière */
			statut = WIFEXITED(st) ? WEXITSTATUS(st)
					       : 128 + WTERMSIG(st);
	return statut;
}
