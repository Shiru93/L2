#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void annoncer(int st)
{
	if (WIFEXITED(st))
		printf("sorti avec %d\n", WEXITSTATUS(st));
	else if (WIFSIGNALED(st))
		printf("tué par le signal %d\n", WTERMSIG(st));
}

int main(void)
{
	int st;
	setvbuf(stdout, NULL, _IOLBF, 0);
	if (fork() == 0)
		exit(7);
	wait(&st);
	annoncer(st);
	if (fork() == 0) {
		kill(getpid(), SIGTERM);
		sleep(1);
	}
	wait(&st);
	annoncer(st);
	return 0;
}
