/* ./ex3 version n */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
	if (argc != 3) return 2;
	char v = argv[1][0];
	int n = atoi(argv[2]);
	for (int i = 0; i < n; ++i) {
		pid_t p = fork();
		if (v == 'a' && p > 0) { wait(NULL); break; }
		if (v == 'b' && p > 0) wait(NULL);
		if (v == 'c' && p == 0) break;
	}
	printf("fin\n");
	fflush(stdout);
	while (wait(NULL) != -1)
		;
	return 0;
}
