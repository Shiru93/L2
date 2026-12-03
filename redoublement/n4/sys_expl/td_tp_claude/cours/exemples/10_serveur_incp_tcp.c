#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT_INCP 1234

ssize_t exact_read(int fd, void *buf, size_t n)
{
	size_t total = 0;
	while (total < n) {
		ssize_t r = read(fd, (char *) buf + total, n - total);
		if (r < 0)
			return -1;
		if (r == 0)
			break;
		total += r;
	}
	return total;
}

int main(void)
{
	int ecoute = socket(AF_INET, SOCK_STREAM, 0), un = 1;
	if (ecoute < 0) {
		perror("socket");
		return 1;
	}
	setsockopt(ecoute, SOL_SOCKET, SO_REUSEADDR, &un, sizeof(un));
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT_INCP),
		.sin_addr.s_addr = htonl(INADDR_ANY) };
	if (bind(ecoute, (struct sockaddr *) &sa, sizeof(sa)) < 0) {
		perror("bind");
		return 1;
	}
	if (listen(ecoute, 128) < 0) {
		perror("listen");
		return 1;
	}
	for (;;) {
		int s = accept(ecoute, NULL, NULL);
		if (s < 0) {
			perror("accept");
			continue;
		}
		uint32_t n;
		if (exact_read(s, &n, 4) == 4) {
			n = htonl(ntohl(n) + 1);
			if (write(s, &n, 4) < 0)
				perror("write");
		}
		close(s);
	}
}
