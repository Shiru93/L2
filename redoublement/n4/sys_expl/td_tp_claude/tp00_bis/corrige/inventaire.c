#include <dirent.h>
#include <stdio.h>

int inventaire(const char *rep)
{
	DIR *d = opendir(rep);
	if (d == NULL) {
		perror(rep);
		return 1;
	}
	int caches = 0, visibles = 0;
	struct dirent *ent;
	while ((ent = readdir(d)) != NULL) {
		if (ent->d_name[0] == '.')
			++caches; /* . et .. comptent aussi */
		else
			++visibles;
	}
	closedir(d);
	printf("%s : %d visibles, %d cachés\n", rep, visibles, caches);
	return 0;
}

int main(int argc, char *argv[])
{
	int statut = 0;
	if (argc == 1)
		return inventaire(".");
	for (int i = 1; i < argc; ++i)
		statut |= inventaire(argv[i]);
	return statut;
}
