#include <stdio.h>
#include <stdlib.h>

#ifndef N
#define N 100000000
#endif

int main(void)
{
	char *texte = malloc(N);
	long histo[26] = { 0 };
	if (texte == NULL) {
		perror("malloc");
		return 1;
	}
	for (size_t i = 0; i < N; ++i)
		texte[i] = 'a' + (i * i + i / 7) % 26;
	for (size_t i = 0; i < N; ++i)
		++histo[texte[i] - 'a'];
	for (int l = 0; l < 26; ++l)
		printf("%c %ld\n", 'a' + l, histo[l]);
	free(texte);
	return 0;
}
