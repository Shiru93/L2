#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <sys/socket.h>

#define PORT_INCP 1234

int main(void)
{
	int sock = socket(AF_INET, SOCK_DGRAM, 0);
	if (sock < 0) {
		perror("socket");
		return 1;
	}
	struct sockaddr_in sa = { .sin_family = AF_INET,
		.sin_port = htons(PORT_INCP),
		.sin_addr.s_addr = htonl(INADDR_ANY) };
	if (bind(sock, (struct sockaddr *) &sa, sizeof(sa)) < 0) {
		perror("bind");
		return 1;
	}
	for (;;) {
		struct sockaddr_in clt;
		socklen_t sl = sizeof(clt);
		uint32_t n;
		if (recvfrom(sock, &n, 4, 0, (struct sockaddr *) &clt, &sl) != 4)
			continue;
		n = htonl(ntohl(n) + 1);
		if (sendto(sock, &n, 4, 0, (struct sockaddr *) &clt, sl) < 0)
			perror("sendto");
	}
}
