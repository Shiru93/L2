/* RAPPEL, UDP 5455. Requête : délai en s (2 octets, ordre réseau) puis texte.
 * Réponse : le texte, après le délai. Un thread par requête. */
#include <arpa/inet.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 5455
#define TEXTE_MAX 200

struct rappel {
	int sock;
	struct sockaddr_in clt;
	socklen_t sl;
	uint16_t delai;
	size_t taille;
	char texte[TEXTE_MAX];
};

void *rappeler(void *arg)
{
	struct rappel *r = arg;
	sleep(r->delai);
	if (sendto(r->sock, r->texte, r->taille, 0,
		   (struct sockaddr *) &r->clt, r->sl) < 0)
		perror("sendto");
	free(r);
	return NULL;
}

int main(void)
{
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT), .sin_addr.s_addr = htonl(INADDR_ANY) };
	if (sock < 0 || bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0) {
		perror("socket/bind");
		return 1;
	}
	for (;;) {
		uint8_t m[2 + TEXTE_MAX];
		/* une structure PAR requête, sur le tas : une variable locale
		 * serait écrasée par la requête suivante */
		struct rappel *r = malloc(sizeof(*r));
		if (r == NULL) {
			perror("malloc");
			return 1;
		}
		r->sl = sizeof(r->clt);
		ssize_t n = recvfrom(sock, m, sizeof(m), 0,
				     (struct sockaddr *) &r->clt, &r->sl);
		if (n < 2) {
			free(r);
			continue;
		}
		memcpy(&r->delai, m, 2);
		r->delai = ntohs(r->delai);
		r->sock = sock;
		r->taille = n - 2;
		memcpy(r->texte, m + 2, r->taille);
		pthread_t t;
		if (pthread_create(&t, NULL, rappeler, r) != 0) {
			fprintf(stderr, "pthread_create\n");
			free(r);
			continue;
		}
		pthread_detach(t);
	}
}
