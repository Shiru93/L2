/* Salon de discussion : un seul thread, poll, port TCP 7778.
 * Ce qu'envoie un client est recopié à tous les autres. Tester avec
 * socat - tcp:127.0.0.1:7778 */
#include <arpa/inet.h>
#include <poll.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 7778
#define MAX_CLIENTS 20

int main(void)
{
	struct pollfd p[1 + MAX_CLIENTS]; /* p[0] : socket d'écoute */
	signal(SIGPIPE, SIG_IGN);
	int sock = socket(AF_INET, SOCK_STREAM, 0), un = 1;
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT), .sin_addr.s_addr = htonl(INADDR_ANY) };
	if (sock < 0) {
		perror("socket");
		return 1;
	}
	setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &un, sizeof(un));
	if (bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0 || listen(sock, 5) < 0) {
		perror("bind/listen");
		return 1;
	}
	p[0].fd = sock;
	p[0].events = POLLIN;
	for (int i = 1; i <= MAX_CLIENTS; ++i) {
		p[i].fd = -1; /* place libre, ignorée par poll */
		p[i].events = POLLIN;
	}
	for (;;) {
		if (poll(p, 1 + MAX_CLIENTS, -1) < 0) {
			perror("poll");
			return 1;
		}
		for (int i = 1; i <= MAX_CLIENTS; ++i) {
			if (p[i].fd < 0 || !(p[i].revents & (POLLIN | POLLHUP | POLLERR)))
				continue;
			char b[1024];
			ssize_t n = read(p[i].fd, b, sizeof(b));
			if (n <= 0) {
				close(p[i].fd);
				p[i].fd = -1;
				continue;
			}
			for (int j = 1; j <= MAX_CLIENTS; ++j)
				if (j != i && p[j].fd >= 0
				    && write(p[j].fd, b, n) < 0)
					perror("write");
		}
		/* les nouveaux EN DERNIER : leur revents n'est pas encore valable */
		if (p[0].revents & POLLIN) {
			int s = accept(sock, NULL, NULL), i = 1;
			if (s < 0) {
				perror("accept");
				continue;
			}
			while (i <= MAX_CLIENTS && p[i].fd >= 0)
				++i;
			if (i > MAX_CLIENTS)
				close(s); /* complet */
			else
				p[i].fd = s;
		}
	}
}
