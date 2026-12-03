#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
	int a = 3, b = 5;
	switch (fork()) {
	case -1:
		perror("fork");
		return 1;
	case 0:
		b = 42;
		printf("enfant : a = %d, b = %d\n", a, b);
		return 0;
	}
	a = -2;
	wait(NULL);
	printf("parent : a = %d, b = %d\n", a, b);
	return 0;
}
