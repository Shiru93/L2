#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void cas(int i)
{
	int st;
	if (fork() == 0) {
		switch (i) {
		case 1: exit(0);
		case 2: exit(300);
		case 3: execlp("false", "false", NULL); exit(9);
		case 4: execlp("cmd_inexistante", "x", NULL); exit(9);
		case 5: kill(getpid(), SIGKILL);
		}
	}
	wait(&st);
	if (WIFEXITED(st))
		printf("cas %d : sorti avec %d\n", i, WEXITSTATUS(st));
	else
		printf("cas %d : signal %d\n", i, WTERMSIG(st));
}

int main(void)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	for (int i = 1; i <= 5; ++i)
		cas(i);
	return 0;
}
