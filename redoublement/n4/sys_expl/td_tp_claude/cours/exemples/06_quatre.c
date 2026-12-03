#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	char buf[4];
	if (argc != 2) {
		fprintf(stderr, "Usage: %s fichier\n", argv[0]);
		return 2;
	}
	int fd = open(argv[1], O_RDONLY);
	if (fd < 0) {
		perror(argv[1]);
		return 1;
	}
	ssize_t n;
	do {
		n = read(fd, buf, 4);
		printf("descripteur %d, n = %zd\n", fd, n);
	} while (n > 0);
	close(fd);
	return 0;
}
