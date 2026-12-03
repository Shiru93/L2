/* cut -d: -f7 /etc/passwd | grep -v nologin | wc -l */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void die(const char *msg)
{
	perror(msg);
	exit(1);
}

int main(void)
{
	int t1[2], t2[2];
	if (pipe(t1) < 0)
		die("pipe");
	switch (fork()) {
	case -1: die("fork");
	case 0:
		dup2(t1[1], 1);
		close(t1[0]); close(t1[1]);
		execlp("cut", "cut", "-d:", "-f7", "/etc/passwd", NULL);
		die("cut");
	}
	close(t1[1]); /* dès que possible : les enfants suivants n'en héritent pas */
	if (pipe(t2) < 0)
		die("pipe");
	switch (fork()) {
	case -1: die("fork");
	case 0:
		dup2(t1[0], 0);
		dup2(t2[1], 1);
		close(t1[0]); close(t2[0]); close(t2[1]);
		execlp("grep", "grep", "-v", "nologin", NULL);
		die("grep");
	}
	close(t1[0]); close(t2[1]);
	switch (fork()) {
	case -1: die("fork");
	case 0:
		dup2(t2[0], 0);
		close(t2[0]);
		execlp("wc", "wc", "-l", NULL);
		die("wc");
	}
	close(t2[0]);
	while (wait(NULL) != -1)
		;
	return 0;
}
