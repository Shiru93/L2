/* saisie -> parent -t1-> enfant 1 (majuscules) -t2-> enfant 2 (numérote) */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void die(const char *m) { perror(m); exit(1); }

void ecrire(int fd, const char *b, ssize_t n)
{
	while (n > 0) {
		ssize_t w = write(fd, b, n);
		if (w < 0)
			die("write");
		b += w;
		n -= w;
	}
}

void majuscules(int in, int out)
{
	char b[1024];
	ssize_t n;
	while ((n = read(in, b, sizeof(b))) > 0) {
		for (ssize_t i = 0; i < n; ++i)
			b[i] = toupper((unsigned char) b[i]);
		ecrire(out, b, n);
	}
}

void numeroter(int in)
{
	char b[1024], num[32];
	ssize_t n;
	int ligne = 0, debut = 1;
	while ((n = read(in, b, sizeof(b))) > 0)
		for (ssize_t i = 0; i < n; ++i) {
			if (debut)
				ecrire(1, num, sprintf(num, "%d: ", ++ligne));
			ecrire(1, b + i, 1);
			debut = b[i] == '\n';
		}
}

int main(void)
{
	int t1[2], t2[2];
	if (pipe(t1) < 0 || pipe(t2) < 0)
		die("pipe");
	switch (fork()) {
	case -1: die("fork");
	case 0:
		close(t1[1]); close(t2[0]);
		majuscules(t1[0], t2[1]);
		exit(0);
	}
	switch (fork()) {
	case -1: die("fork");
	case 0:
		close(t1[0]); close(t1[1]); close(t2[1]);
		numeroter(t2[0]);
		exit(0);
	}
	close(t1[0]); close(t2[0]); close(t2[1]);
	char b[1024];
	ssize_t n;
	while ((n = read(0, b, sizeof(b))) > 0)
		ecrire(t1[1], b, n);
	close(t1[1]);
	while (wait(NULL) != -1)
		;
	return 0;
}
