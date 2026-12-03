/* client_rappel ip delai texte [delai texte]... */
#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 5455
#define TEXTE_MAX 200

int main(int argc, char *argv[])
{
	struct sockaddr_in srv = { .sin_family = AF_INET, .sin_port = htons(PORT) };
	if (argc < 4 || argc % 2 != 0) {
		fprintf(stderr, "Usage: %s ip delai texte...\n", argv[0]);
		return 1;
	}
	if (inet_pton(AF_INET, argv[1], &srv.sin_addr) != 1) {
		fprintf(stderr, "adresse invalide\n");
		return 1;
	}
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0) {
		perror("socket");
		return 1;
	}
	int nb = 0;
	for (int i = 2; i < argc; i += 2, ++nb) {
		uint8_t m[2 + TEXTE_MAX];
		uint16_t d;
		size_t l = strlen(argv[i + 1]);
		if (sscanf(argv[i], "%hu", &d) != 1 || l > TEXTE_MAX) {
			fprintf(stderr, "argument invalide\n");
			return 1;
		}
		d = htons(d);
		memcpy(m, &d, 2);
		memcpy(m + 2, argv[i + 1], l);
		if (sendto(sock, m, 2 + l, 0, (struct sockaddr *) &srv, sizeof(srv)) < 0) {
			perror("sendto");
			return 1;
		}
	}
	for (int i = 0; i < nb; ++i) {
		char b[TEXTE_MAX];
		ssize_t n = recvfrom(sock, b, sizeof(b), 0, NULL, NULL);
		if (n < 0) {
			perror("recvfrom");
			return 1;
		}
		printf("%.*s\n", (int) n, b); /* pas de '\0' dans le message */
		fflush(stdout);
	}
	close(sock);
	return 0;
}
