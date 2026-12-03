#include "../squelettes/calc.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

uint8_t calculer(char op, uint32_t a, uint32_t b, uint32_t *r)
{
	switch (op) {
	case '+': *r = a + b; return OK;
	case '-': *r = a - b; return OK;
	case '*': *r = a * b; return OK;
	case '/':
		if (b == 0)
			return ERR_DIV;
		*r = a / b;
		return OK;
	}
	return ERR_OP;
}

int main(void)
{
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0) {
		perror("socket");
		exit(1);
	}
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT_CALC),
		.sin_addr.s_addr = htonl(INADDR_ANY) };
	if (bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0) {
		perror("bind");
		exit(1);
	}
	for (;;) {
		uint8_t req[TAILLE_REQ + 1], rep[TAILLE_REP];
		struct sockaddr_in clt;
		socklen_t sl = sizeof(clt); /* à remettre à chaque tour */
		/* un octet de plus : permet de DÉTECTER un message trop long */
		ssize_t n = recvfrom(sock, req, sizeof(req), 0,
				     (struct sockaddr *) &clt, &sl);
		if (n < 0) {
			perror("recvfrom");
			continue; /* un serveur ne meurt pas pour si peu */
		}
		uint32_t a, b, r = 0;
		if (n != TAILLE_REQ) {
			rep[0] = ERR_MSG;
		} else {
			memcpy(&a, req + 1, 4);
			memcpy(&b, req + 5, 4);
			rep[0] = calculer(req[0], ntohl(a), ntohl(b), &r);
		}
		r = htonl(r);
		memcpy(rep + 1, &r, 4);
		if (sendto(sock, rep, TAILLE_REP, 0,
			   (struct sockaddr *) &clt, sl) < 0)
			perror("sendto");
	}
}
