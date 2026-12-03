/* Attend une ligne au clavier, 2 secondes au plus. */
#include <poll.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	struct pollfd p = { .fd = 0, .events = POLLIN };
	int r = poll(&p, 1, 2000);
	if (r < 0) {
		perror("poll");
		return 1;
	}
	if (r == 0) {
		printf("trop tard\n");
		return 0;
	}
	if (p.revents & (POLLIN | POLLHUP)) {
		char b[100];
		ssize_t n = read(0, b, sizeof(b));
		printf("%zd octets\n", n);
	}
	return 0;
}
