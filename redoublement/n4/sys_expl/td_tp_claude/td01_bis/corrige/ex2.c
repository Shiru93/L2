#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
	pid_t a = fork();
	pid_t b = 1;
	if (a > 0)
		b = fork();
	if (a == 0 || b == 0)
		printf("X\n");
	else
		printf("Y\n");
	fflush(stdout); /* ajouté pour pouvoir compter à travers un tube */
	fork();
	printf("Z\n");
	fflush(stdout);
	while (wait(NULL) != -1)
		;
	return 0;
}
