#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	int k = argc < 2 ? 2 : atoi(argv[1]);
	char s[12];
	if (k == 0) {
		printf("feuille\n");
		return 0;
	}
	printf("k=%d ", k);
	sprintf(s, "%d", k - 1);
	fork();
	execl("./double", "double", s, NULL);
	printf("jamais\n");
	return 1;
}
