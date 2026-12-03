/* Parent : lit « a op b » sur stdin. Enfant : calcule. Deux tubes, des lignes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void die(const char *m) { perror(m); exit(1); }

/* Lit une ligne octet par octet. Retourne 1, ou 0 en fin de fichier. */
int lire_ligne(int fd, char *b, size_t sz)
{
	size_t n = 0;
	char c;
	while (read(fd, &c, 1) == 1) {
		if (c == '\n') {
			b[n] = '\0';
			return 1;
		}
		if (n < sz - 1)
			b[n++] = c;
	}
	return 0;
}

void envoyer(int fd, const char *s)
{
	if (write(fd, s, strlen(s)) < 0)
		die("write");
}

void calculer(int in, int out)
{
	char l[256], r[256];
	long a, b;
	char op;
	while (lire_ligne(in, l, sizeof(l))) {
		if (sscanf(l, "%ld %c %ld", &a, &op, &b) != 3)
			strcpy(r, "erreur : syntaxe\n");
		else if (op == '+')
			sprintf(r, "%ld\n", a + b);
		else if (op == '-')
			sprintf(r, "%ld\n", a - b);
		else if (op == '*')
			sprintf(r, "%ld\n", a * b);
		else if (op == '/' && b != 0)
			sprintf(r, "%ld\n", a / b);
		else
			strcpy(r, "erreur : opération\n");
		envoyer(out, r);
	}
}

int main(void)
{
	int aller[2], retour[2];
	if (pipe(aller) < 0 || pipe(retour) < 0)
		die("pipe");
	switch (fork()) {
	case -1: die("fork");
	case 0:
		close(aller[1]);
		close(retour[0]);
		calculer(aller[0], retour[1]);
		exit(0);
	}
	close(aller[0]);
	close(retour[1]);
	char l[200], r[256];
	while (fgets(l, sizeof(l) - 1, stdin) != NULL) {
		if (strchr(l, '\n') == NULL)
			strcat(l, "\n"); /* sinon l'enfant attendrait la suite */
		envoyer(aller[1], l);
		if (!lire_ligne(retour[0], r, sizeof(r)))
			break;
		printf("= %s\n", r);
	}
	close(aller[1]);
	close(retour[0]);
	wait(NULL);
	return 0;
}
