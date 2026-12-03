# TD2 bis : exec et statuts

> Miroir du **TD2** · résumé §3 · sur papier · 1 h · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 2](../cours/cours02.md)

## Exercice 1 : echo à deux voix

```c
int main(int argc, char *argv[])
{
	printf("debut\n");
	fflush(stdout);
	char *v[] = { "titi", argv[argc - 1], argv[1], NULL, "toto", NULL };
	if (fork() == 0) {
		v[1] = argv[0];
		execv("/bin/echo", v);
		printf("rate\n");
		exit(3);
	}
	wait(NULL);
	execv("/bin/echo", v);
	printf("fin\n");
	return 0;
}
```

On lance `./ex1 un deux trois`.

1. Dessine `argv` et `v` juste avant le `fork`.
2. Donne l'affichage exact. L'ordre est-il fixé ?
3. Pourquoi `titi` n'est-il jamais affiché ? Et `toto` ?
4. La ligne `v[1] = argv[0]` change-t-elle le tableau du parent ?
5. On remplace `"/bin/echo"` par `"echo"` dans les deux `execv`. Qu'affiche le programme ?

## Exercice 2 : le compte à rebours qui se dédouble

Programme `double`, lancé depuis son répertoire :

```c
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
```

1. Combien de processus en tout pour `./double 2` ? Dessine l'arbre, en notant les `exec`.
2. Soit u(k) le nombre de processus. Donne u(0), la relation entre u(k) et u(k−1), puis u(k).
3. Combien de `feuille` et de `jamais` ?
4. Dans un terminal, aucun `k=...` n'apparaît. Pourquoi ? Combien y en aurait-il si stdout était non bufferisée ?
5. Le terminal rend parfois l'invite de commande **avant** les dernières `feuille`. Pourquoi ?

## Exercice 3 : lire un statut

Le parent fait `wait(&st)`, puis affiche `WEXITSTATUS` si `WIFEXITED`, sinon `WTERMSIG`. Que voit-il quand l'enfant exécute :

1. `exit(0);`
2. `exit(300);`
3. `execlp("false", "false", NULL); exit(9);`
4. `execlp("cmd_inexistante", "x", NULL); exit(9);`
5. `kill(getpid(), SIGKILL);`

## Exercice 4 : cinq erreurs

Ce programme devrait lancer `wc -l` **en parallèle** sur chaque fichier donné en argument, puis attendre. Trouve les cinq erreurs et corrige-les.

```c
int main(int argc, char *argv[])
{
	for (int i = 0; i < argc; ++i) {
		switch (fork()) {
		case -1:
			perror("fork");
			return 1;
		case 0:
			execlp("wc", "-l", argv[i]);
			perror("execlp");
		}
		wait(NULL);
	}
	return 0;
}
```
