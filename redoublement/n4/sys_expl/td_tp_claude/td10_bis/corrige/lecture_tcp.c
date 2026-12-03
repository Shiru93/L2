#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

ssize_t exact_write(int fd, const void *buf, size_t n)
{
	size_t fait = 0;
	while (fait < n) {
		ssize_t w = write(fd, (const char *) buf + fait, n - fait);
		if (w < 0)
			return -1;
		fait += w;
	}
	return fait;
}

/* Retourne la longueur de la ligne (sans '\n', avec '\0' ajouté), -1 en cas
 * d'erreur ou de fin de fichier avant le '\n', -2 si la ligne est trop longue. */
ssize_t lire_ligne(int fd, char *buf, size_t size)
{
	size_t n = 0;
	char c;
	while (read(fd, &c, 1) == 1) {
		if (c == '\n') {
			buf[n] = '\0';
			return n;
		}
		if (n == size - 1)
			return -2;
		buf[n++] = c;
	}
	return -1;
}

int main(void)
{
	int t[2];
	char b[8];
	if (pipe(t) < 0)
		return 1;
	exact_write(t[1], "GET\n\nlongue ligne\nfin", 21);
	close(t[1]);
	ssize_t n = lire_ligne(t[0], b, 8);
	printf("%zd %s\n", n, b);
	printf("%zd\n", lire_ligne(t[0], b, 8));
	printf("%zd\n", lire_ligne(t[0], b, 8));
	return 0;
}
