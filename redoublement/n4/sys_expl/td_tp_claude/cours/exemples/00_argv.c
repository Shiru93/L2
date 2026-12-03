#include <stdio.h>

extern char **environ;

int main(int argc, char *argv[])
{
	printf("argc = %d\n", argc);
	for (int i = 0; i <= argc; ++i)
		printf("argv[%d] = %s\n", i, argv[i] == NULL ? "NULL" : argv[i]);
	int n = 0;
	while (environ[n] != NULL)
		++n;
	printf("%d variables, la première : %s\n", n, n > 0 ? environ[0] : "aucune");
	return 0;
}
