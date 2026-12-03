#define _XOPEN_SOURCE 700
/* ./client hote nombre : getaddrinfo, puis INCP sur TCP */
#include <arpa/inet.h>
#include <inttypes.h>
#include <netdb.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	uint32_t n;
	if (argc != 3 || sscanf(argv[2], "%" SCNu32, &n) != 1) {
		fprintf(stderr, "Usage: %s hote nombre\n", argv[0]);
		return 1;
	}
	struct addrinfo *res, hints = { .ai_socktype = SOCK_STREAM };
	int st = getaddrinfo(argv[1], "1234", &hints, &res);
	if (st != 0) {
		fprintf(stderr, "%s\n", gai_strerror(st));
		return 2;
	}
	int s = -1;
	for (struct addrinfo *c = res; c != NULL; c = c->ai_next) {
		s = socket(c->ai_family, c->ai_socktype, c->ai_protocol);
		if (s < 0)
			continue;
		if (connect(s, c->ai_addr, c->ai_addrlen) == 0)
			break;      /* connecté */
		close(s);
		s = -1;             /* essayer l'adresse suivante */
	}
	freeaddrinfo(res);
	if (s < 0) {
		fprintf(stderr, "connexion impossible\n");
		return 3;
	}
	n = htonl(n);
	if (write(s, &n, 4) != 4) {
		perror("write");
		return 4;
	}
	size_t total = 0;
	while (total < 4) {
		ssize_t r = read(s, (char *) &n + total, 4 - total);
		if (r <= 0) {
			fprintf(stderr, "réponse incomplète\n");
			return 5;
		}
		total += r;
	}
	printf("%" PRIu32 "\n", ntohl(n));
	close(s);
	return 0;
}
