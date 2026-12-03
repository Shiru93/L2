#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

struct foo { uint32_t n; char c; uint32_t m; };

void htonfoo(const struct foo *src, uint8_t *dest)
{
	uint32_t n = htonl(src->n), m = htonl(src->m);
	memcpy(dest, &n, 4);
	memcpy(dest + 4, &m, 4);
	memcpy(dest + 8, &src->c, 1);
}

void ntohfoo(const uint8_t *src, struct foo *dest)
{
	uint32_t n, m;
	memcpy(&n, src, 4);
	memcpy(&m, src + 4, 4);
	memcpy(&dest->c, src + 8, 1);
	dest->n = ntohl(n);
	dest->m = ntohl(m);
}

int main(void)
{
	struct foo x, y;
	memset(&x, 0, sizeof(x)); /* pour un remplissage lisible */
	x.n = 127;
	x.c = 'A';
	x.m = 564;
	uint8_t d[9], *p = (uint8_t *) &x;
	printf("struct (%zu octets) : ", sizeof(x));
	for (size_t i = 0; i < sizeof(x); ++i)
		printf("%02x ", p[i]);
	htonfoo(&x, d);
	printf("\nmessage (9 octets) : ");
	for (int i = 0; i < 9; ++i)
		printf("%02x ", d[i]);
	ntohfoo(d, &y);
	printf("\n%u %c %u\n", y.n, y.c, y.m);
	return 0;
}
