# TD1 bis : processus, fork, wait

> Miroir du **TD1** · résumé §3 · sur papier · 1 h 15 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 1](../cours/cours01.md)

## Exercice 1 : le petit déjeuner

| Tâche | Durée | Doit attendre |
|---|---|---|
| G : griller le pain | 2 | |
| B : beurrer le pain | 1 | G |
| E : chauffer l'eau | 3 | |
| T : infuser le thé | 2 | E |
| O : presser l'orange | 1 | |
| S : servir | 1 | B, T, O |

1. Durée avec une seule personne ?
2. Dessine le graphe de dépendances.
3. Durée minimale avec autant de personnes qu'on veut ? Quel chemin l'impose ?
4. Combien de personnes suffisent pour l'atteindre ?
5. On achète un grille-pain deux fois plus rapide. Que gagne-t-on ?

## Exercice 2 : qui est qui ?

```c
int main(void)
{
	pid_t a = fork();
	pid_t b = 1;
	if (a > 0)
		b = fork();
	if (a == 0 || b == 0)
		printf("X\n");
	else
		printf("Y\n");
	fork();
	printf("Z\n");
	while (wait(NULL) != -1)
		;
	return 0;
}
```

On lance le programme dans un terminal.

1. Dessine l'arbre des processus, en indiquant la valeur de `a` et `b` dans chacun.
2. Combien de processus en tout (avec l'initial) ? Combien de X, de Y, de Z ?
3. Peut-on voir un Z avant le Y ? Le **dernier** affichage peut-il être un X ?

## Exercice 3 : trois boucles presque pareilles

```c
for (int i = 0; i < n; ++i) {
	pid_t p = fork();
	/* LIGNE */
}
printf("fin\n");
while (wait(NULL) != -1)
	;
```

Pour chaque LIGNE, dessine l'arbre pour n = 3, puis donne le nombre de `fin` en fonction de n.

- (a) `if (p > 0) { wait(NULL); break; }`
- (b) `if (p > 0) wait(NULL);`
- (c) `if (p == 0) break;`

Dans quel(s) cas l'ordre dans lequel les processus affichent `fin` est-il entièrement fixé ? Donne-le.

## Exercice 4 : le A fantôme

```c
printf("A");
fork();
printf("B\n");
fork();
while (wait(NULL) != -1)
	;
return 0;
```

1. Qu'affiche-t-il dans un terminal ?
2. Que contient `f` après `./a.out > f` ? Combien de lignes ?
3. Quelle instruction ajouter, et où, pour n'avoir qu'un seul A dans les deux cas ?

## Exercice 5 : à l'envers

Écris le programme qui crée cet arbre :

```
P ── A ── C
 └── B
```

Chaque processus affiche son nom. L'ordre des affichages doit **toujours** être `C`, `A`, `B`, `P`. Seuls `fork`, `wait`, `exit` et `printf` sont permis.
