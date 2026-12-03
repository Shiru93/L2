#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
	for (int i = 0; i < 2; ++i) {
		if (fork() == 0)
			printf("enfant né au tour %d\n", i);
		fflush(stdout);
	}
	while (wait(NULL) != -1)
		;
	return 0;
}
