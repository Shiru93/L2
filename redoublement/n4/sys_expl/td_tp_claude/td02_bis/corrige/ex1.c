#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	printf("debut\n");
	fflush(stdout);
	char *v[] = { "titi", argv[argc - 1], argv[1], NULL, "toto", NULL };
	if (fork() == 0) {
		v[1] = argv[0];
		execv("/bin/echo", v);
		printf("rate\n");
		exit(3);
	}
	wait(NULL);
	execv("/bin/echo", v);
	printf("fin\n");
	return 0;
}
