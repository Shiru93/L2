#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
	printf("A");
	fork();
	printf("B\n");
	fork();
	while (wait(NULL) != -1)
		;
	return 0;
}
