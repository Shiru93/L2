#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 64

/* Minishell avec ?  (statut précédent), cd, exit n, et « ; » entre commandes */
int main(void)
{
	char ligne[1024];
	int statut = 0;
	for (;;) {
		printf("[%d]> ", statut);
		fflush(stdout);
		if (fgets(ligne, sizeof(ligne), stdin) == NULL)
			break;
		char *reste, *cmd = strtok_r(ligne, ";\n", &reste);
		for (; cmd != NULL; cmd = strtok_r(NULL, ";\n", &reste)) {
			char *args[MAX_ARGS + 1], *r2;
			int n = 0;
			for (char *m = strtok_r(cmd, " \t", &r2);
			     m != NULL && n < MAX_ARGS;
			     m = strtok_r(NULL, " \t", &r2))
				args[n++] = m;
			args[n] = NULL;
			if (n == 0)
				continue;
			if (strcmp(args[0], "exit") == 0)
				return n > 1 ? atoi(args[1]) : statut;
			if (strcmp(args[0], "cd") == 0) {
				/* commande interne : un enfant ne changerait
				 * que SON répertoire courant */
				const char *dest = n > 1 ? args[1] : getenv("HOME");
				statut = dest == NULL || chdir(dest) < 0;
				if (statut)
					perror("cd");
				continue;
			}
			pid_t p = fork();
			if (p < 0) {
				perror("fork");
				return 1;
			}
			if (p == 0) {
				execvp(args[0], args);
				perror(args[0]);
				_exit(127);
			}
			int st;
			waitpid(p, &st, 0);
			statut = WIFEXITED(st) ? WEXITSTATUS(st)
					       : 128 + WTERMSIG(st);
		}
	}
	printf("\n");
	return statut;
}
