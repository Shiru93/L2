#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFSZ 4096

/* Lit exactement n octets, sauf fin de fichier. */
ssize_t exact_read(int fd, void *buf, size_t n)
{
	size_t total = 0;
	while (total < n) {
		ssize_t r = read(fd, (char *) buf + total, n - total);
		if (r < 0)
			return -1;
		if (r == 0)
			break;
		total += r;
	}
	return total;
}

int ouvrir(const char *nom)
{
	int fd = open(nom, O_RDONLY);
	if (fd < 0) {
		perror(nom);
		exit(2);
	}
	return fd;
}

int main(int argc, char *argv[])
{
	if (argc != 3) {
		fprintf(stderr, "Usage: %s f1 f2\n", argv[0]);
		return 2;
	}
	int f1 = ouvrir(argv[1]), f2 = ouvrir(argv[2]);
	char a[BUFSZ], b[BUFSZ];
	long pos = 1;
	ssize_t na, nb;
	do {
		na = exact_read(f1, a, BUFSZ);
		nb = exact_read(f2, b, BUFSZ);
		if (na < 0 || nb < 0) {
			perror("read");
			return 2;
		}
		ssize_t min = na < nb ? na : nb;
		for (ssize_t i = 0; i < min; ++i, ++pos)
			if (a[i] != b[i]) {
				printf("diffèrent à l'octet %ld\n", pos);
				return 1;
			}
		if (na != nb) {
			printf("fin de %s\n", na < nb ? argv[1] : argv[2]);
			return 1;
		}
	} while (na > 0);
	close(f1);
	close(f2);
	return 0;
}
