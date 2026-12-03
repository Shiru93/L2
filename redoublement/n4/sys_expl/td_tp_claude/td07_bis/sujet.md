# TD7 bis : tubes et dup2

> Miroir du **TD7** · résumé §7 · sur papier · 1 h 15 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 7](../cours/cours07.md)

## Exercice 1 : six comportements

`main` crée `tube`, fait un `fork`, l'enfant exécute `enfant()` puis se termine. Le parent exécute `parent()`, puis `wait(&st)`, et affiche le signal qui a tué l'enfant s'il y en a un.

Sauf mention contraire :
```c
void enfant(void) { close(tube[0]); /* CODE ENFANT */ }
void parent(void) {
	char b[3]; ssize_t n;
	close(tube[1]);
	while ((n = read(tube[0], b, 2)) > 0) {
		write(1, b, n);
		write(1, "|", 1);
	}
	write(1, "\n", 1);
}
```

1. Enfant : `write(tube[1], "abcde", 5);`
2. Même enfant, mais le parent **ne ferme pas** `tube[1]`.
3. Enfant : `sleep(1); write(tube[1], "foo\n", 4);`. Parent : `close(tube[1]); close(tube[0]);` et rien d'autre.
4. Enfant : `dup2(tube[1], 1); close(tube[1]); printf("foo\n"); write(1, "bar\n", 4);`
5. Enfant : `dup2(tube[1], 1); close(tube[1]); execlp("echo", "echo", "-n", "salut", NULL); printf("jamais\n");`
6. Enfant : écrit 100 000 octets en un `write`. Parent : appelle `wait(NULL)` **avant** sa boucle de lecture.

## Exercice 2 : trois commandes

Écris en C l'équivalent de :
```bash
cut -d: -f7 /etc/passwd | grep -v nologin | wc -l
```
1. Combien de tubes, de `fork`, de `dup2` ?
2. Écris le programme.
3. Pour **chaque** extrémité de tube, qui doit la fermer ? Que se passe-t-il si l'enfant `grep` garde ouverte l'extrémité d'écriture de **son** tube d'entrée ?

## Exercice 3 : parler à sort

Le parent veut envoyer trois lignes à un enfant `sort`, puis lire le résultat et l'afficher avec `> ` devant chaque ligne.

1. Pourquoi faut-il **deux** tubes ?
2. Un étudiant lit le résultat avant de fermer l'extrémité d'écriture. Qui est bloqué, dans quel appel, et pourquoi ?
3. Écris le programme.
4. Avec 10 Mo à trier, le même programme marche-t-il ? Et si on remplace `sort` par `cat` ?
