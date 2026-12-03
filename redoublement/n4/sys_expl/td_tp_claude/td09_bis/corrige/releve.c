#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct releve {
	uint16_t station;
	int16_t temp;       /* en dixièmes de degré */
	uint32_t date;
	char *lieu;         /* chaîne allouée sur le tas */
};
/* message : station(2) temp(2) date(4) longueur(1) lieu(longueur), sans '\0' */
#define ENTETE 9
#define MSG_MAX (ENTETE + 255)

/* Retourne la taille du message, ou -1 si le lieu est trop long. */
int htonreleve(const struct releve *src, uint8_t *dest)
{
	size_t l = strlen(src->lieu);
	if (l > 255)
		return -1;
	uint16_t s = htons(src->station);
	uint16_t t = htons((uint16_t) src->temp);
	uint32_t d = htonl(src->date);
	memcpy(dest, &s, 2);
	memcpy(dest + 2, &t, 2);
	memcpy(dest + 4, &d, 4);
	dest[8] = l;
	memcpy(dest + ENTETE, src->lieu, l);
	return ENTETE + l;
}

/* n : nombre d'octets reçus. Retourne 0, ou -1 si le message est invalide. */
int ntohreleve(const uint8_t *src, size_t n, struct releve *dest)
{
	uint16_t s, t;
	uint32_t d;
	if (n < ENTETE || n != (size_t) ENTETE + src[8])
		return -1; /* ne JAMAIS croire une longueur reçue sans vérifier */
	memcpy(&s, src, 2);
	memcpy(&t, src + 2, 2);
	memcpy(&d, src + 4, 4);
	dest->station = ntohs(s);
	dest->temp = (int16_t) ntohs(t);
	dest->date = ntohl(d);
	dest->lieu = malloc(src[8] + 1);
	if (dest->lieu == NULL)
		return -1;
	memcpy(dest->lieu, src + ENTETE, src[8]);
	dest->lieu[src[8]] = '\0';
	return 0;
}

int main(void)
{
	struct releve a = { 513, -57, 1000, "Brest" }, b;
	uint8_t m[MSG_MAX];
	int n = htonreleve(&a, m);
	for (int i = 0; i < n; ++i)
		printf("%02x ", m[i]);
	printf("(%d octets)\n", n);
	printf("tronqué : %d\n", ntohreleve(m, n - 1, &b));
	if (ntohreleve(m, n, &b) < 0)
		return 1;
	printf("%u %d %u %s\n", b.station, b.temp, b.date, b.lieu);
	free(b.lieu);
	return 0;
}
