#include <stdio.h>
#include <string.h>

extern char **environ;

/* Retourne l'adresse de la valeur de la variable nom, NULL si elle n'existe pas. */
const char *valeur(const char *nom)
{
	size_t l = strlen(nom);
	for (char **e = environ; *e != NULL; ++e)
		/* tester le '=' : sinon HO trouverait HOME */
		if (strncmp(*e, nom, l) == 0 && (*e)[l] == '=')
			return *e + l + 1;
	return NULL;
}

int main(int argc, char *argv[])
{
	int statut = 0;
	if (argc < 2) {
		fprintf(stderr, "Usage: %s NOM...\n", argv[0]);
		return 2;
	}
	for (int i = 1; i < argc; ++i) {
		const char *v = valeur(argv[i]);
		if (v == NULL) {
			fprintf(stderr, "%s: variable absente\n", argv[i]);
			statut = 1;
		} else {
			printf("%s\n", v);
		}
	}
	return statut;
}
