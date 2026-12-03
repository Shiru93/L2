# TD5 bis : corrigé

## Ex. 1 ([telesiege.c](corrige/telesiege.c))
1. `int en_attente = 0`, un mutex pour elle, un sémaphore `depart` à **0**.
2.
```c
pthread_mutex_lock(&verrou);
if (++en_attente == 4) {
	en_attente = 0;
	demarrer();
	for (int i = 0; i < 3; ++i)
		sem_post(&depart);
	pthread_mutex_unlock(&verrou);
} else {
	pthread_mutex_unlock(&verrou);
	sem_wait(&depart);
}
glisser();
```
Le quatrième ne dort pas : **3** `post` suffisent.

3. **Interblocage** : le premier dort en tenant le mutex, personne d'autre ne peut entrer.
4. Oui, si un skieur du premier groupe a rendu le mutex sans être encore arrivé à son `sem_wait`. Ici ce n'est pas grave pour le **compte** : il y a 3 jetons par siège et 3 dormeurs par siège. Mais un skieur peut glisser avec le départ d'un autre groupe. Pour l'interdire, il faut une barrière à deux portillons (TP5 bis).
5. Deux sièges partent, les 2 derniers skieurs attendent pour toujours.

## Ex. 2 ([imprimante.c](corrige/imprimante.c))
1. `libres` = **3**, `documents` = **0**.
2.
```c
void deposer(int doc) {
	sem_wait(&libres);
	pthread_mutex_lock(&verrou_queue);
	bac[queue] = doc;
	queue = (queue + 1) % CAP;
	sem_post(&documents);
	pthread_mutex_unlock(&verrou_queue);
}
int retirer(void) {
	sem_wait(&documents);
	int doc = bac[tete];
	tete = (tete + 1) % CAP;
	sem_post(&libres);
	return doc;
}
```
3. `queue` : **oui**, plusieurs employés l'utilisent. `tete` : **non**, une seule imprimante. Avec deux imprimantes, il faut un second mutex pour `tete`.

   Le `post` peut se faire dans le verrou ou juste après, les deux sont corrects : le dépôt est déjà terminé. Dans le verrou, le raisonnement « k-ième `post` = k-ième dépôt » est immédiat.
4. Bac plein. Un employé prend le mutex, puis dort sur `libres`. L'imprimante veut le mutex pour retirer : elle ne l'aura jamais, donc ne postera jamais `libres`.
5. Après le `join` de tous les employés, `main` dépose un document spécial (−1). L'imprimante s'arrête en le voyant.

## Ex. 3 ([musee.c](corrige/musee.c), dates mesurées)
1. Visites 0→3, 2→5, 4→7, puis nettoyage **7→11**.
2. V1 visite de 0 à 3 et revient à 3, V2 de 2 à 5 et revient à 5… Si chacun revient dès sa sortie, les visites se chevauchent toujours : `nb_visiteurs` ne retombe jamais à 0.
3. `sem_t tourniquet` à **1**. Visiteur : `wait(tourniquet); post(tourniquet);` en tout premier. Agent : `wait(tourniquet)` avant `wait(salle_vide)`, et `post(tourniquet)` à la fin. On obtient : visite 0→3, nettoyage **3→7**, visites 7→10 et 7→10.
4. Oui. Ce n'est **pas** un problème : ce visiteur attendra alors sur `salle_vide` (s'il est le premier), puis entrera après le nettoyage.
5. Un sémaphore `places` à 20. Visiteur : `wait(places)` **après** le tourniquet et **avant** de prendre `maj`, `post(places)` à la sortie. S'il attendait en tenant `maj`, les sortants ne pourraient plus décrémenter `nb_visiteurs` : interblocage.
