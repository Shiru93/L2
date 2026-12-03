#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int est_premier(int n)
{
	if (n < 2)
		return 0;
	for (int d = 2; d * d <= n; ++d)
		if (n % d == 0)
			return 0;
	return 1;
}

/* Nombre de premiers dans [1, 100 * K], un enfant par centaine :
 * au plus 25 premiers par centaine, donc ça tient dans un statut (0 à 255). */
int main(int argc, char *argv[])
{
	int K;
	if (argc != 2 || sscanf(argv[1], "%d", &K) != 1 || K < 1) {
		fprintf(stderr, "Usage: %s K\n", argv[0]);
		return 1;
	}
	for (int i = 0; i < K; ++i) {
		switch (fork()) {
		case -1:
			perror("fork");
			return 1;
		case 0: {
			int c = 0;
			for (int n = 100 * i + 1; n <= 100 * (i + 1); ++n)
				c += est_premier(n);
			exit(c);
		}
		}
	}
	int total = 0, st;
	while (wait(&st) != -1) {
		if (!WIFEXITED(st)) {
			fprintf(stderr, "un enfant est mort anormalement\n");
			return 1;
		}
		total += WEXITSTATUS(st);
	}
	printf("%d\n", total);
	return 0;
}
