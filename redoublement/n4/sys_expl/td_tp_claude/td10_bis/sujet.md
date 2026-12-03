# TD10 bis : protocoles sur TCP, poll

> Miroir du **TD10** · résumé §9 · sur papier · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 10](../cours/cours10.md)

## Exercice 1 : où s'arrête le message ?

1. Le serveur fait `write(s, "bonjour", 7)` puis `write(s, "monde", 5)`. Que peut renvoyer le premier `read(s, buf, 100)` du client ? Cite au moins trois possibilités.
2. Écris `ssize_t exact_write(int fd, const void *buf, size_t n);`.
3. Écris `ssize_t lire_ligne(int fd, char *buf, size_t size);` : lit jusqu'à `'\n'`, qu'elle retire, et ajoute `'\0'`. Renvoie la longueur, −1 (erreur, ou connexion fermée avant la fin de la ligne) ou −2 (ligne trop longue).
4. Pour chaque cas, choisis : taille fixe, délimiteur, longueur annoncée ou fermeture. Justifie.
   - a) une position GPS ;
   - b) un pseudo tapé au clavier ;
   - c) une photo, **suivie** d'autres requêtes sur la même connexion ;
   - d) une sauvegarde de taille inconnue, générée à la volée, dernière chose envoyée ;
   - e) un texte qui peut contenir n'importe quel octet.

## Exercice 2 : un dictionnaire distant

Le client peut **lire** ou **écrire** la valeur d'une clé, plusieurs fois par connexion. Clés : 255 octets au plus. Valeurs : 65 535 octets au plus.

1. Propose un format binaire pour les deux requêtes et pour la réponse (statut : ok, absent, invalide).
2. Écris, en hexadécimal, la requête « lire la clé `chat` ».
3. Comment le serveur sait-il que le client a fini ses requêtes ?
4. Écris, côté serveur, la lecture d'une requête « lire ». On dispose d'`exact_read`.
5. Le serveur reçoit un code d'opération inconnu. Pourquoi vaut-il mieux fermer la connexion plutôt que passer à la requête suivante ?
6. Le serveur a un thread par client et un tableau partagé. Un thread cherche une valeur sous mutex, rend le mutex, **puis** l'envoie. Quel est le bug ? Comment le corriger sans envoyer sous mutex ?
7. Pourquoi ne pas simplement envoyer sous mutex ?

## Exercice 3 : poll

Le programme lance deux enfants, chacun relié par un tube, et recopie ce qu'ils écrivent.

```c
struct pollfd p[2] = { { .fd = t0, .events = POLLIN },
                       { .fd = t1, .events = POLLIN } };
for (;;) {
	poll(p, 2, -1);
	for (int i = 0; i < 2; ++i)
		if (p[i].events & POLLIN) {
			char b[256];
			ssize_t n = read(p[i].fd, b, sizeof(b));
			printf("[%d] %s", i, b);
		}
}
```

1. Trouve les **quatre** erreurs.
2. Pourquoi ne pas faire `read` sur t0, puis sur t1, en boucle, sans `poll` ?
3. Réécris la boucle : elle s'arrête quand les deux enfants ont fini.
4. Un seul des deux enfants a fini. Que se passe-t-il si on ne met pas `fd = -1` ?
