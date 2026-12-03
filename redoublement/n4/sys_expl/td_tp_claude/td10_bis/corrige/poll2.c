/* Lit deux enfants en même temps ; lignes préfixées ; s'arrête quand les deux ont fini. */
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int lancer(const char *cmd)
{
	int t[2];
	if (pipe(t) < 0) {
		perror("pipe");
		exit(1);
	}
	switch (fork()) {
	case -1:
		perror("fork");
		exit(1);
	case 0:
		dup2(t[1], 1);
		close(t[0]);
		close(t[1]);
		execlp("sh", "sh", "-c", cmd, NULL);
		perror("sh");
		_exit(127);
	}
	close(t[1]);
	return t[0];
}

int main(void)
{
	struct pollfd p[2];
	p[0].fd = lancer("for i in 1 2 3; do echo rapide $i; sleep 0.2; done");
	p[1].fd = lancer("for i in 1 2; do sleep 0.5; echo lent $i; done");
	p[0].events = p[1].events = POLLIN;
	int ouverts = 2;
	while (ouverts > 0) {
		if (poll(p, 2, -1) < 0) {
			perror("poll");
			return 1;
		}
		for (int i = 0; i < 2; ++i) {
			if (!(p[i].revents & (POLLIN | POLLHUP)))
				continue;
			char b[256];
			ssize_t n = read(p[i].fd, b, sizeof(b));
			if (n <= 0) {
				close(p[i].fd);
				p[i].fd = -1; /* poll ignore les fd négatifs */
				--ouverts;
				continue;
			}
			printf("[%d] %.*s", i, (int) n, b);
			fflush(stdout);
		}
	}
	while (wait(NULL) != -1)
		;
	return 0;
}
