#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

struct total {
	long octets;
	int fichiers, reps;
};

void parcourir(const char *chemin, struct total *t)
{
	struct stat st;
	/* lstat et pas stat : on ne suit pas les liens symboliques */
	if (lstat(chemin, &st) < 0) {
		perror(chemin);
		return;
	}
	if (S_ISREG(st.st_mode)) {
		t->fichiers++;
		t->octets += st.st_size;
		return;
	}
	if (!S_ISDIR(st.st_mode))
		return;
	t->reps++;
	DIR *d = opendir(chemin);
	if (d == NULL) {
		perror(chemin);
		return;
	}
	struct dirent *e;
	while ((e = readdir(d)) != NULL) {
		if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0)
			continue; /* sinon récursion infinie */
		size_t l = strlen(chemin) + strlen(e->d_name) + 2;
		char *fils = malloc(l);
		if (fils == NULL) {
			perror("malloc");
			exit(1);
		}
		snprintf(fils, l, "%s/%s", chemin, e->d_name);
		parcourir(fils, t);
		free(fils);
	}
	closedir(d);
}

int main(int argc, char *argv[])
{
	struct total t = { 0, 0, 0 };
	parcourir(argc < 2 ? "." : argv[1], &t);
	printf("%d fichiers, %d répertoires, %ld octets\n",
	       t.fichiers, t.reps, t.octets);
	return 0;
}
