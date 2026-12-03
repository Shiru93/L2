#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	size_t cap_l = 16, cap_m = 16, n = 0, max = 0;
	char *ligne = malloc(cap_l), *meilleure = malloc(cap_m);
	if (ligne == NULL || meilleure == NULL) {
		perror("malloc");
		return 1;
	}
	int c;
	do {
		c = getchar();
		if (c != '\n' && c != EOF) {
			if (n == cap_l) {
				char *tmp = realloc(ligne, cap_l *= 2);
				if (tmp == NULL) {
					perror("realloc");
					free(ligne);
					free(meilleure);
					return 1;
				}
				ligne = tmp;
			}
			ligne[n++] = c;
		} else {
			if (n > max) {
				/* pas de copie : on échange les deux tableaux */
				char *t = ligne; ligne = meilleure; meilleure = t;
				size_t k = cap_l; cap_l = cap_m; cap_m = k;
				max = n;
			}
			n = 0;
		}
	} while (c != EOF);
	/* pas de '\0' : on écrit exactement max octets */
	fwrite(meilleure, 1, max, stdout);
	printf("\n%zu octets\n", max);
	free(ligne);
	free(meilleure);
	return 0;
}
