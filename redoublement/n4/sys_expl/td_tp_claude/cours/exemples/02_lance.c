#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	int st;
	if (argc < 2) {
		fprintf(stderr, "Usage: %s cmd [args]\n", argv[0]);
		return 2;
	}
	switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
		execvp(argv[1], argv + 1);
		perror(argv[1]); /* seulement si exec a échoué */
		exit(127);
	}
	wait(&st);
	if (WIFEXITED(st))
		printf("[statut %d]\n", WEXITSTATUS(st));
	return 0;
}
