/* redirige entree sortie cmd args   équivaut à   cmd args <entree >sortie */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
	if (argc < 4) {
		fprintf(stderr, "Usage: %s entree sortie cmd [args]\n", argv[0]);
		return 2;
	}
	int in = open(argv[1], O_RDONLY);
	if (in < 0) {
		perror(argv[1]);
		return 1;
	}
	int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (out < 0) {
		perror(argv[2]);
		return 1;
	}
	if (dup2(in, 0) < 0 || dup2(out, 1) < 0) {
		perror("dup2");
		return 1;
	}
	close(in);
	close(out);
	execvp(argv[3], argv + 3); /* pas de fork : rien à faire après */
	perror(argv[3]);           /* sur 2, qui n'est pas redirigé */
	return 127;
}
