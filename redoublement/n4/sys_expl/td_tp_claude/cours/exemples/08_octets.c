#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>

void print_bytes(void *buf, size_t n)
{
	uint8_t *p = buf;
	for (size_t i = 0; i < n; ++i)
		printf("%02x ", p[i]);
	printf("\n");
}

int main(void)
{
	uint32_t n = 0x11223344;
	uint32_t r = htonl(n);
	print_bytes(&n, 4);
	print_bytes(&r, 4);
	printf("%x %x %x\n", n >> 8, n & 0xff, n >> 16 & 0xff);
	return 0;
}
