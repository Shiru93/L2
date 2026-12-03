#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFSZ 4096

void ecrire_tout(int fd, const char *buf, size_t n)
{
	while (n > 0) {
		ssize_t w = write(fd, buf, n);
		if (w < 0) {
			perror("write");
			exit(1);
		}
		buf += w;
		n -= w;
	}
}

int main(int argc, char *argv[])
{
	int mode = O_TRUNC, i = 1;
	if (argc > 1 && strcmp(argv[1], "-a") == 0) {
		mode = O_APPEND;
		++i;
	}
	if (i != argc - 1) {
		fprintf(stderr, "Usage: %s [-a] fichier\n", argv[0]);
		return 2;
	}
	int fd = open(argv[i], O_WRONLY | O_CREAT | mode, 0666);
	if (fd < 0) {
		perror(argv[i]);
		return 1;
	}
	char buf[BUFSZ];
	ssize_t n;
	while ((n = read(0, buf, BUFSZ)) > 0) {
		ecrire_tout(1, buf, n);
		ecrire_tout(fd, buf, n);
	}
	if (n < 0) {
		perror("read");
		return 1;
	}
	close(fd);
	return 0;
}
