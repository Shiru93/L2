#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "Usage: %s fichier...\n", argv[0]);
		return 1;
	}
	for (int i = 1; i < argc; ++i) {
		switch (fork()) {
		case -1:
			perror("fork");
			return 1;
		case 0:
			execlp("wc", "wc", "-l", argv[i], NULL);
			perror("execlp");
			exit(127);
		}
	}
	while (wait(NULL) != -1)
		;
	return 0;
}
