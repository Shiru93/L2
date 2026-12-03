#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	int fd = open("sortie.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0) {
		perror("open");
		return 1;
	}
	if (dup2(fd, 1) < 0) {
		perror("dup2");
		return 1;
	}
	close(fd);
	printf("je pars dans le fichier\n");
	fprintf(stderr, "je reste dans le terminal\n");
	return 0;
}
