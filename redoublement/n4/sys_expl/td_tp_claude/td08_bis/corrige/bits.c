#include <stdint.h>
#include <stdio.h>
#include <string.h>

uint32_t rgba(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	return (uint32_t) r << 24 | (uint32_t) g << 16 | (uint32_t) b << 8 | a;
}
int nb_bits(uint32_t n)
{
	int c = 0;
	for (; n != 0; n >>= 1)
		c += n & 1;
	return c;
}
uint32_t masque(int k) /* 0 <= k <= 32 */
{
	return k == 0 ? 0 : ~(uint32_t) 0 << (32 - k);
}
uint32_t reseau(uint32_t ip, int k) { return ip & masque(k); }
uint32_t diffusion(uint32_t ip, int k) { return ip | ~masque(k); }

int petit_boutiste(void)
{
	uint16_t n = 1;
	uint8_t o;
	memcpy(&o, &n, 1);
	return o == 1;
}
void put32(uint8_t *d, uint32_t n) /* marche sur TOUTE machine */
{
	d[0] = n >> 24;
	d[1] = n >> 16;
	d[2] = n >> 8;
	d[3] = n;
}
uint32_t get32(const uint8_t *s)
{
	return (uint32_t) s[0] << 24 | (uint32_t) s[1] << 16
	       | (uint32_t) s[2] << 8 | s[3];
}
void ip(uint32_t n)
{
	printf("%u.%u.%u.%u\n", n >> 24, n >> 16 & 255, n >> 8 & 255, n & 255);
}
int main(void)
{
	uint32_t n = 0xCAFE4201;
	uint8_t o[4], m[4];
	printf("bleu 0x%x, vert 0x%x\n", n >> 8 & 0xff, n >> 16 & 0xff);
	printf("poser 4 : %x, effacer 0 : %x, inverser 31 : %x\n",
	       n | 1u << 4, n & ~1u, n ^ 1u << 31);
	printf("%x %d %d\n", rgba(0x12, 0x34, 0x56, 0x78), nb_bits(n), nb_bits(0));
	ip(masque(20)); ip(masque(0)); ip(masque(32));
	uint32_t a = 192u << 24 | 168 << 16 | 77 << 8 | 130;
	ip(reseau(a, 20)); ip(diffusion(a, 20)); ip(reseau(a, 26)); ip(diffusion(a, 26));
	put32(o, 1000);
	printf("%02x %02x %02x %02x -> %u, petit %d\n", o[0], o[1], o[2], o[3], get32(o), petit_boutiste());
	memcpy(m, &n, 4);
	printf("memoire : %02x %02x %02x %02x\n", m[0], m[1], m[2], m[3]);
	uint16_t x = 300, y;
	y = (uint16_t) (x << 8 | x >> 8);
	printf("%u\n", y);
	return 0;
}
