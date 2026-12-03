#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void moi(const char *nom)
{
	printf("%s\n", nom);
	fflush(stdout);
}

pid_t creer(void)
{
	pid_t p = fork();
	if (p < 0) {
		perror("fork");
		exit(1);
	}
	return p;
}

int main(void)
{
	if (creer() == 0) {          /* A */
		if (creer() == 0) {  /* C */
			moi("C");
			exit(0);
		}
		wait(NULL);          /* C avant A */
		moi("A");
		exit(0);
	}
	wait(NULL);                  /* A avant B */
	if (creer() == 0) {
		moi("B");
		exit(0);
	}
	wait(NULL);
	moi("P");
	return 0;
}
