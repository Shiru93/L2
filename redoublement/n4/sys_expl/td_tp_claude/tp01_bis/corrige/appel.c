#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define N 4

int main(void)
{
	int durees[N] = { 3, 1, 4, 2 };
	pid_t pids[N];
	int somme = 0;
	for (int i = 0; i < N; ++i) {
		pids[i] = fork();
		if (pids[i] < 0) {
			perror("fork");
			return 1;
		}
		if (pids[i] == 0) {
			sleep(durees[i]);
			exit(durees[i]);
		}
	}
	for (int i = 0; i < N; ++i) {
		int st;
		if (waitpid(pids[i], &st, 0) < 0) {
			perror("waitpid");
			return 1;
		}
		if (WIFEXITED(st)) {
			printf("enfant %d : %d\n", i, WEXITSTATUS(st));
			fflush(stdout);
			somme += WEXITSTATUS(st);
		}
	}
	printf("somme %d\n", somme);
	return 0;
}
