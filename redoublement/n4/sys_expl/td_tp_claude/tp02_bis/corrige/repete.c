#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	int n;
	if (argc < 3 || sscanf(argv[1], "%d", &n) != 1 || n < 1) {
		fprintf(stderr, "Usage: %s n cmd [args]\n", argv[0]);
		return 2;
	}
	int st = 0;
	for (int i = 1; i <= n; ++i) {
		switch (fork()) {
		case -1:
			perror("fork");
			return 2;
		case 0:
			execvp(argv[2], argv + 2);
			perror(argv[2]);
			exit(127);
		}
		wait(&st);
		if (WIFEXITED(st) && WEXITSTATUS(st) == 0) {
			fprintf(stderr, "réussite à l'essai %d\n", i);
			return 0;
		}
	}
	fprintf(stderr, "échec après %d essais\n", n);
	return WIFEXITED(st) ? WEXITSTATUS(st) : 128 + WTERMSIG(st);
}
