#include "../squelettes/calc.h"
#include <arpa/inet.h>
#include <inttypes.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s adresse_ipv4\n", argv[0]);
		return 1;
	}
	struct sockaddr_in srv = { .sin_family = AF_INET,
		.sin_port = htons(PORT_CALC) };
	if (inet_pton(AF_INET, argv[1], &srv.sin_addr) != 1) {
		fprintf(stderr, "%s : adresse invalide\n", argv[1]);
		return 1;
	}
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0) {
		perror("socket");
		return 1;
	}
	uint32_t a, b;
	char op;
	while (printf("> "), fflush(stdout),
	       scanf("%" SCNu32 " %c %" SCNu32, &a, &op, &b) == 3) {
		uint8_t req[TAILLE_REQ], rep[TAILLE_REP];
		a = htonl(a);
		b = htonl(b);
		req[0] = op;
		memcpy(req + 1, &a, 4);
		memcpy(req + 5, &b, 4);
		int recu = 0;
		for (int essai = 0; essai < 3 && !recu; ++essai) {
			if (sendto(sock, req, TAILLE_REQ, 0,
				   (struct sockaddr *) &srv, sizeof(srv)) < 0) {
				perror("sendto");
				return 1;
			}
			struct pollfd p = { .fd = sock, .events = POLLIN };
			if (poll(&p, 1, 1000) > 0
			    && recvfrom(sock, rep, TAILLE_REP, 0, NULL, NULL)
			       == TAILLE_REP)
				recu = 1;
		}
		uint32_t r;
		memcpy(&r, rep + 1, 4);
		if (!recu)
			printf("pas de réponse\n");
		else if (rep[0] == OK)
			printf("%" PRIu32 "\n", ntohl(r));
		else
			printf("erreur %d\n", rep[0]);
	}
	printf("\n");
	close(sock);
	return 0;
}
