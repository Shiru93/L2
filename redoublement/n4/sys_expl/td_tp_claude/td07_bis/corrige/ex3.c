/* Le parent fait trier des lignes par sort et récupère le résultat. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
	const char *mots = "poire\nananas\nkiwi\n";
	int aller[2], retour[2];
	if (pipe(aller) < 0 || pipe(retour) < 0) {
		perror("pipe");
		return 1;
	}
	switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
		dup2(aller[0], 0);
		dup2(retour[1], 1);
		close(aller[0]); close(aller[1]);
		close(retour[0]); close(retour[1]);
		execlp("sort", "sort", NULL);
		perror("sort");
		exit(1);
	}
	close(aller[0]);
	close(retour[1]);
	if (write(aller[1], mots, strlen(mots)) < 0)
		perror("write");
	close(aller[1]); /* AVANT de lire : sort attend la fin de fichier */
	char b[256];
	ssize_t n;
	int premier = 1;
	while ((n = read(retour[0], b, sizeof(b))) > 0)
		for (ssize_t i = 0; i < n; ++i) {
			if (premier)
				printf("> ");
			putchar(b[i]);
			premier = b[i] == '\n';
		}
	close(retour[0]);
	wait(NULL);
	return 0;
}
