/* ./ex1 numero_du_cas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int tube[2];
char gros[100000];

void ecrire(int fd, const char *s, size_t n)
{
	if (write(fd, s, n) < 0)
		perror("write");
}

void enfant(int cas)
{
	close(tube[0]);
	switch (cas) {
	case 1: case 2: ecrire(tube[1], "abcde", 5); break;
	case 3: sleep(1); ecrire(tube[1], "foo\n", 4); break;
	case 4:
		dup2(tube[1], 1); close(tube[1]);
		printf("foo\n"); ecrire(1, "bar\n", 4);
		break;
	case 5:
		dup2(tube[1], 1); close(tube[1]);
		execlp("echo", "echo", "-n", "salut", NULL);
		printf("jamais\n");
		break;
	case 6: ecrire(tube[1], gros, sizeof(gros)); break;
	}
}

void parent(int cas)
{
	char b[3];
	ssize_t n;
	if (cas != 2)
		close(tube[1]);
	if (cas == 3) {
		close(tube[0]);
		return;
	}
	if (cas == 6)
		wait(NULL);
	while ((n = read(tube[0], b, 2)) > 0) {
		ecrire(1, b, n);
		ecrire(1, "|", 1);
	}
	ecrire(1, "\n", 1);
}

int main(int argc, char *argv[])
{
	int cas = argc > 1 ? atoi(argv[1]) : 1, st = 0;
	if (pipe(tube) < 0) return 1;
	switch (fork()) {
	case -1: return 1;
	case 0: enfant(cas); return 0;
	}
	parent(cas);
	wait(&st);
	if (WIFSIGNALED(st))
		printf("enfant tué par signal %d\n", WTERMSIG(st));
	return 0;
}
