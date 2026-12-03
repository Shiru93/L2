#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

/* si_ok cmd1 [args] -- cmd2 [args]   équivaut à   cmd1 args && cmd2 args */
int main(int argc, char *argv[])
{
	int s = 1;
	while (s < argc && strcmp(argv[s], "--") != 0)
		++s;
	if (s == 1 || s >= argc - 1) {
		fprintf(stderr, "Usage: %s cmd1 ... -- cmd2 ...\n", argv[0]);
		return 2;
	}
	argv[s] = NULL; /* coupe argv en deux tableaux terminés par NULL */
	int st;
	switch (fork()) {
	case -1:
		perror("fork");
		return 2;
	case 0:
		execvp(argv[1], argv + 1);
		perror(argv[1]);
		exit(127);
	}
	wait(&st);
	if (WIFSIGNALED(st))
		return 128 + WTERMSIG(st);
	if (WEXITSTATUS(st) != 0)
		return WEXITSTATUS(st);
	/* plus rien à faire ensuite : pas besoin de fork */
	execvp(argv[s + 1], argv + s + 1);
	perror(argv[s + 1]);
	return 127;
}
