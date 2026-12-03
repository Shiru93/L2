#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

/* ex. 1 */
int lire_octet(int fd)
{
	unsigned char c; /* unsigned : 0xFF doit donner 255, pas -1 */
	return read(fd, &c, 1) == 1 ? c : EOF;
}

int lire_mot(int fd, char *buf, size_t size)
{
	int c;
	size_t n = 0;
	while ((c = lire_octet(fd)) != EOF && isspace(c))
		;
	for (; c != EOF && !isspace(c); c = lire_octet(fd))
		if (n < size - 1)
			buf[n++] = c; /* le surplus est lu mais ignoré */
	buf[n] = '\0';
	return n > 0 ? (int) n : EOF;
}

long compter_mots(int fd)
{
	int c, dans_mot = 0;
	long n = 0;
	while ((c = lire_octet(fd)) != EOF) {
		if (!isspace(c) && !dans_mot)
			++n;
		dans_mot = !isspace(c);
	}
	return n;
}

int lire_int(int fd, int *n)
{
	int c, signe = 1, r = 0, chiffres = 0;
	while ((c = lire_octet(fd)) != EOF && isspace(c))
		;
	if (c == EOF)
		return EOF;
	if (c == '-' || c == '+') {
		signe = c == '-' ? -1 : 1;
		c = lire_octet(fd);
	}
	for (; c >= '0' && c <= '9'; c = lire_octet(fd)) {
		r = 10 * r + (c - '0');
		chiffres = 1;
	}
	if (!chiffres)
		return 0;
	*n = signe * r;
	return 1;
}

int lire_u16_gros(int fd, uint16_t *n)
{
	int fort = lire_octet(fd);
	int faible = lire_octet(fd);
	if (fort == EOF || faible == EOF)
		return EOF;
	*n = (uint16_t) (fort << 8 | faible);
	return 1;
}

/* ex. 2 : tampon d'écriture */
#define SZ 8
static char tampon[SZ];
static size_t nb = 0;

int vider(void)
{
	size_t fait = 0;
	while (fait < nb) {
		ssize_t w = write(1, tampon + fait, nb - fait);
		if (w < 0)
			return EOF;
		fait += w;
	}
	nb = 0;
	return 0;
}

int ecrire_octet(int c)
{
	tampon[nb++] = c;
	if ((nb == SZ || c == '\n') && vider() == EOF)
		return EOF;
	return (unsigned char) c;
}

int main(void)
{
	char m[5];
	int a, b, t[2];
	uint16_t u;
	if (pipe(t) < 0)
		return 1;
	if (write(t[1], "  abcdefg -42 +7 \x12\x34un deux\ntrois", 33) != 33)
		return 1;
	close(t[1]);
	int l = lire_mot(t[0], m, sizeof(m));
	int r1 = lire_int(t[0], &a), r2 = lire_int(t[0], &b);
	int r3 = lire_u16_gros(t[0], &u);
	printf("%d %s | %d %d | %d %d | %d %x\n", l, m, r1, a, r2, b, r3, u);
	printf("%ld\n", compter_mots(t[0]));
	fflush(stdout);
	for (const char *s = "bonjour tout le monde\nfin"; *s; ++s)
		ecrire_octet(*s);
	vider();
	if (write(1, "\n", 1) < 0)
		return 1;
	return 0;
}
