#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
struct s1 { char c; uint16_t s; char t[5]; uint64_t n; char d; };
struct s2 { uint16_t a; uint32_t b; char z[3]; };
struct s3 { uint64_t n; uint16_t s; char c; char t[5]; char d; };
int main(void)
{
	printf("s1 c%zu s%zu t%zu n%zu d%zu taille %zu\n", offsetof(struct s1, c), offsetof(struct s1, s), offsetof(struct s1, t), offsetof(struct s1, n), offsetof(struct s1, d), sizeof(struct s1));
	printf("s2 a%zu b%zu z%zu taille %zu\n", offsetof(struct s2, a), offsetof(struct s2, b), offsetof(struct s2, z), sizeof(struct s2));
	printf("s3 taille %zu\n", sizeof(struct s3));
	return 0;
}
