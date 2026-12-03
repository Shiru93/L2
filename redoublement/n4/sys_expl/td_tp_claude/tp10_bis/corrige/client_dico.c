/* client_dico ip : lignes « lire cle » ou « ecrire cle valeur avec espaces » */
#include "dico.h"
#include "sys_utils.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

int connexion(const char *ip)
{
	struct sockaddr_in srv = { .sin_family = AF_INET,
		.sin_port = htons(PORT_DICO) };
	if (inet_pton(AF_INET, ip, &srv.sin_addr) != 1) {
		fprintf(stderr, "%s : adresse invalide\n", ip);
		exit(2);
	}
	int s = socket(AF_INET, SOCK_STREAM, 0);
	if (s < 0)
		perror_exit("socket");
	if (connect(s, (struct sockaddr *) &srv, sizeof(srv)) < 0)
		perror_exit("connect");
	return s;
}

void envoyer(int s, uint8_t op, const char *cle, const char *val)
{
	uint8_t m[2 + CLE_MAX + 2 + 4096];
	size_t lc = strlen(cle), n = 2 + lc;
	m[0] = op;
	m[1] = lc;
	memcpy(m + 2, cle, lc);
	if (op == ECRIRE) {
		uint16_t lv = htons(strlen(val));
		memcpy(m + n, &lv, 2);
		memcpy(m + n + 2, val, strlen(val));
		n += 2 + strlen(val);
	}
	for (size_t fait = 0; fait < n;) {
		ssize_t w = write(s, m + fait, n - fait);
		if (w < 0)
			perror_exit("write");
		fait += w;
	}
}

void recevoir(int s)
{
	uint8_t e[3];
	uint16_t l;
	if (exact_read(s, e, 3) != 3) {
		fprintf(stderr, "connexion fermée\n");
		exit(1);
	}
	memcpy(&l, e + 1, 2);
	l = ntohs(l);
	char *v = malloc_or_exit(l + 1);
	if (exact_read(s, v, l) != l) {
		fprintf(stderr, "réponse tronquée\n");
		exit(1);
	}
	v[l] = '\0';
	printf("%s%s\n", e[0] == OK ? "ok " : e[0] == ABSENT ? "absent" : "invalide", v);
	fflush(stdout);
	free(v);
}

int main(int argc, char *argv[])
{
	if (argc != 2) {
		fprintf(stderr, "Usage: %s adresse_ipv4\n", argv[0]);
		return 2;
	}
	int s = connexion(argv[1]);
	char ligne[2048], cle[CLE_MAX + 1], val[2048];
	while (fgets(ligne, sizeof(ligne), stdin) != NULL) {
		if (sscanf(ligne, "lire %255s", cle) == 1)
			envoyer(s, LIRE, cle, NULL);
		else if (sscanf(ligne, "ecrire %255s %2047[^\n]", cle, val) == 2)
			envoyer(s, ECRIRE, cle, val);
		else {
			fprintf(stderr, "lire CLE | ecrire CLE VALEUR\n");
			continue;
		}
		recevoir(s);
	}
	close(s);
	return 0;
}
