#include <stdio.h>

int main(int argc, char *argv[])
{
	for (int i = argc - 1; i >= 1; --i) {
		/* la chaîne elle-même, à l'endroit, avec putchar seulement */
		for (char *p = argv[i]; *p != '\0'; ++p)
			putchar(*p);
		putchar(i == 1 ? '\n' : ' ');
	}
	if (argc == 1)
		putchar('\n');
	return 0;
}
