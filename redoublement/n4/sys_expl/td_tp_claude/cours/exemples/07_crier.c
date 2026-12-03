/* Le parent répète son entrée dans un tube, l'enfant crie (CM7). */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void copier(int fdin, int fdout, int crier)
{
	char buf[1024];
	ssize_t n;
	while ((n = read(fdin, buf, sizeof(buf))) > 0) {
		if (crier)
			for (ssize_t i = 0; i < n; ++i)
				buf[i] = toupper((unsigned char) buf[i]);
		if (write(fdout, buf, n) < 0) {
			perror("write");
			exit(1);
		}
	}
}

int main(void)
{
	int tube[2];
	if (pipe(tube) < 0) {
		perror("pipe");
		return 1;
	}
	switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
		close(tube[1]);
		copier(tube[0], 1, 1);
		close(tube[0]);
		return 0;
	}
	close(tube[0]);
	copier(0, tube[1], 0);
	close(tube[1]); /* sans ça, l'enfant n'a jamais la fin */
	wait(NULL);
	return 0;
}
