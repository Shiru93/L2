#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define BUFSZ 4096

int compter(int fd, const char *nom)
{
	char buf[BUFSZ];
	ssize_t n;
	long l = 0, m = 0, o = 0;
	int dans_mot = 0; /* HORS de la boucle : un mot peut être coupé entre deux read */
	while ((n = read(fd, buf, BUFSZ)) > 0) {
		o += n;
		for (ssize_t i = 0; i < n; ++i) {
			int blanc = isspace((unsigned char) buf[i]);
			l += buf[i] == '\n';
			m += !blanc && !dans_mot;
			dans_mot = !blanc;
		}
	}
	if (n < 0) {
		perror(nom);
		return 1;
	}
	printf("%ld %ld %ld %s\n", l, m, o, nom);
	return 0;
}

int main(int argc, char *argv[])
{
	int statut = 0;
	if (argc == 1)
		return compter(0, "-");
	for (int i = 1; i < argc; ++i) {
		int fd = open(argv[i], O_RDONLY);
		if (fd < 0) {
			perror(argv[i]);
			statut = 1;
			continue; /* on traite quand même les suivants */
		}
		statut |= compter(fd, argv[i]);
		close(fd);
	}
	return statut;
}
