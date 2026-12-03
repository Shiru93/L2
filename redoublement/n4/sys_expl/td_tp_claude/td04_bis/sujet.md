# TD4 bis : sémaphores

> Miroir du **TD4** · résumé §5 · sur papier · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 4](../cours/cours04.md)

## Exercice 1 : ping-pong

`main` initialise `a` à X et `b` à Y, lance `ping` et `pong`, puis les attend.

```c
void *ping(void *arg) {
	for (int i = 0; i < 2; ++i) {
		sem_wait(&a);
		printf("ping\n");
		sem_post(&b);
	}
	return NULL;
}
void *pong(void *arg) {
	for (int i = 0; i < 2; ++i) {
		sem_wait(&b);
		printf("pong\n");
		sem_post(&a);
	}
	return NULL;
}
```

1. X = 1, Y = 0 : affichage(s) ?
2. X = 0, Y = 1 ?
3. X = 0, Y = 0 ?
4. X = 1, Y = 1 : quels affichages sont possibles ? `ping ping pong pong` en fait-il partie ?
5. X = 1, Y = 0, mais `pong` fait 3 tours : que se passe-t-il ?
6. X = 1, Y = 0, mais `ping` fait `sem_post(&a)` au lieu de `sem_post(&b)` ?

## Exercice 2 : A et B, puis C

Trois threads font chacun `boulot(100000)` puis affichent leur lettre. Les trois boulots doivent pouvoir se faire en même temps.

1. Avec deux sémaphores, C s'affiche après A **et** après B, l'ordre de A et B étant libre.
2. Même question avec **un seul** sémaphore.
3. On veut maintenant A, puis B **et** C dans un ordre libre. Combien de `post` faut-il après A ? Pourquoi pas un seul ?

## Exercice 3 : trois verrous

```c
void *f1(void *x) { lock(&m1); lock(&m2); travail(); unlock(&m2); unlock(&m1); return NULL; }
void *f2(void *x) { lock(&m2); lock(&m3); travail(); unlock(&m3); unlock(&m2); return NULL; }
void *f3(void *x) { lock(&m3); lock(&m1); travail(); unlock(&m1); unlock(&m3); return NULL; }
```

1. Donne un scénario d'interblocage.
2. Est-il possible si seuls f1 et f2 s'exécutent ?
3. Corrige en changeant **une seule** fonction. Pourquoi ça suffit ?
4. Ça marche 10 000 fois de suite aux tests. Le programme est-il correct ?

## Exercice 4 : graphe

Durées : M 1, T 1, R 2, D 2, S 3, F 1. Contraintes : T et D attendent M ; R attend T ; F attend D, R et S.

1. Dessine le graphe. Durée séquentielle ? Durée minimale ?
2. Combien de threads suffisent, **thread initial compris** ?
3. Écris le programme, avec le moins de sémaphores possible (`tache("M", 1)` exécute une tâche).
