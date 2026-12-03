#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	size_t cap = 2, n = 0;
	int *t = malloc(cap * sizeof(int));
	if (t == NULL) {
		perror("malloc");
		return 1;
	}
	for (int i = 0; i < 9; ++i) {
		if (n == cap) {
			int *tmp = realloc(t, 2 * cap * sizeof(int));
			if (tmp == NULL) {
				perror("realloc");
				free(t);
				return 1;
			}
			t = tmp;
			cap *= 2;
			printf("plein : capacité %zu\n", cap);
		}
		t[n++] = i * i;
	}
	printf("n = %zu, cap = %zu, dernier = %d\n", n, cap, t[n - 1]);
	free(t);
	return 0;
}
