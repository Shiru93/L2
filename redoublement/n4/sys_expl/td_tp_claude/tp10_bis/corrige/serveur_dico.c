#include "dico.h"
#include "sys_utils.h"
#include <arpa/inet.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>

#define MAX 1000

struct entree { char *cle, *val; };
struct entree dico[MAX];
int nb = 0;
pthread_mutex_t verrou;

/* Retourne une COPIE de la valeur (à libérer) ou NULL. Une copie, car l'original
 * peut être remplacé par un autre thread dès que le verrou est rendu. */
char *chercher(const char *cle)
{
	char *res = NULL;
	pthread_mutex_lock(&verrou);
	for (int i = 0; i < nb; ++i)
		if (strcmp(dico[i].cle, cle) == 0) {
			res = strdup(dico[i].val);
			break;
		}
	pthread_mutex_unlock(&verrou);
	return res;
}

/* Prend possession de val. */
uint8_t ranger(const char *cle, char *val)
{
	uint8_t st = OK;
	int i = 0;
	pthread_mutex_lock(&verrou);
	while (i < nb && strcmp(dico[i].cle, cle) != 0)
		++i;
	if (i < nb) {
		free(dico[i].val);
		dico[i].val = val;
	} else if (nb < MAX) {
		dico[nb].cle = strdup(cle);
		dico[nb++].val = val;
	} else {
		free(val);
		st = INVALIDE;
	}
	pthread_mutex_unlock(&verrou);
	return st;
}

int ecrire_tout(int fd, const void *buf, size_t n)
{
	size_t fait = 0;
	while (fait < n) {
		ssize_t w = write(fd, (const char *) buf + fait, n - fait);
		if (w < 0)
			return -1;
		fait += w;
	}
	return 0;
}

int repondre(int s, uint8_t statut, const char *val)
{
	size_t l = val == NULL ? 0 : strlen(val);
	uint16_t lr = htons(l);
	uint8_t *m = malloc_or_exit(3 + l);
	m[0] = statut;
	memcpy(m + 1, &lr, 2);
	if (l > 0)
		memcpy(m + 3, val, l);
	int r = ecrire_tout(s, m, 3 + l);
	free(m);
	return r;
}

/* Traite UNE requête. Retourne 0, ou -1 s'il faut fermer la connexion. */
int traiter(int s)
{
	uint8_t e[2]; /* op, longueur de la clé */
	char cle[CLE_MAX + 1];
	if (exact_read(s, e, 2) != 2 || exact_read(s, cle, e[1]) != e[1])
		return -1;
	cle[e[1]] = '\0';
	if (e[0] == LIRE) {
		char *v = chercher(cle);
		int r = repondre(s, v == NULL ? ABSENT : OK, v);
		free(v);
		return r;
	}
	if (e[0] == ECRIRE) {
		uint16_t l;
		if (exact_read(s, &l, 2) != 2)
			return -1;
		l = ntohs(l);
		char *v = malloc_or_exit(l + 1);
		if (exact_read(s, v, l) != l) {
			free(v);
			return -1;
		}
		v[l] = '\0';
		return repondre(s, ranger(cle, v), NULL);
	}
	/* op inconnue : on ne sait plus où commence la requête suivante */
	repondre(s, INVALIDE, NULL);
	return -1;
}

void *ouvrier(void *arg)
{
	int s = *(int *) arg;
	free(arg);
	while (traiter(s) == 0)
		;
	close(s);
	return NULL;
}

int main(void)
{
	signal(SIGPIPE, SIG_IGN); /* un client parti ne doit pas tuer le serveur */
	pthread_mutex_init(&verrou, NULL);
	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0)
		perror_exit("socket");
	int un = 1; /* relancer tout de suite après un arrêt */
	setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &un, sizeof(un));
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT_DICO),
		.sin_addr.s_addr = htonl(INADDR_ANY) };
	if (bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0)
		perror_exit("bind");
	if (listen(sock, 10) < 0)
		perror_exit("listen");
	for (;;) {
		int s = accept(sock, NULL, NULL);
		if (s < 0) {
			perror("accept");
			continue;
		}
		int *p = malloc_or_exit(sizeof(int));
		*p = s;
		pthread_t t;
		if (pthread_create(&t, NULL, ouvrier, p) != 0) {
			fprintf(stderr, "pthread_create\n");
			close(s);
			free(p);
			continue;
		}
		pthread_detach(t);
	}
}
