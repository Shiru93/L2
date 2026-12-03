#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define BUFSZ 4096

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s source destination\n", argv[0]);
		return 2;
	}
	int src = open(argv[1], O_RDONLY); /* d'abord la source : si elle manque, */
	if (src < 0) {                     /* on ne crée rien */
		perror(argv[1]);
		return 1;
	}
	int dst = open(argv[2], O_WRONLY | O_CREAT | O_EXCL, 0600);
	if (dst < 0) {
		perror(argv[2]);
		return 1;
	}
	char buf[BUFSZ];
	ssize_t n;
	while ((n = read(src, buf, BUFSZ)) > 0) {
		ssize_t fait = 0;
		while (fait < n) {
			ssize_t w = write(dst, buf + fait, n - fait);
			if (w < 0) {
				perror("write");
				return 1;
			}
			fait += w;
		}
	}
	if (n < 0) {
		perror("read");
		return 1;
	}
	close(src);
	close(dst);
	return 0;
}
