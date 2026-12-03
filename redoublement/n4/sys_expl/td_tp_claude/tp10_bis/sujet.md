# TP10 bis : TCP, threads et poll

> Miroir du **TP10** · résumé §9 · sur machine · 4 h, plusieurs séances · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 10](../cours/cours10.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : le protocole DICO
Un dictionnaire partagé, en TCP, port **7777** ([dico.h](squelettes/dico.h)). Les fonctions de [sys_utils.h](squelettes/sys_utils.h) (celles du TP10) sont utilisables. Compile avec `gcc -Wall -Wvla -std=gnu99 -g -pthread serveur_dico.c sys_utils.c -o serveur_dico`.

| Message | Contenu |
|---|---|
| LIRE | `1`, lclé (1 octet), clé |
| ECRIRE | `2`, lclé (1), clé, lval (2, ordre réseau), valeur |
| réponse | statut (1), lval (2, ordre réseau), valeur |

Statuts : 0 ok, 1 absent, 2 invalide. Aucune chaîne n'est envoyée avec son `'\0'`. Le client peut faire plusieurs requêtes et ferme quand il a fini.

1. Écris la socket d'écoute et une boucle `accept` qui sert un client à la fois. Ajoute `SO_REUSEADDR` (`man 7 socket`) : à quoi sert-il quand tu relances le serveur ?
2. Écris `int traiter(int s)`, qui traite **une** requête et renvoie −1 s'il faut fermer. Commence par LIRE, avec un dictionnaire rempli d'avance.
3. Teste sans client, d'abord d'un coup, puis **en morceaux** :
```bash
printf '\1\4chat' | socat -t1 - tcp:127.0.0.1:7777 | od -An -tx1
(printf '\1'; sleep 1; printf '\4ch'; sleep 1; printf 'at') | socat -t1 - tcp:127.0.0.1:7777 | od -An -tx1
```
   Si la seconde échoue, qu'as-tu oublié ?
4. Ajoute ECRIRE. La réponse part en **un seul** `write` (ou plusieurs, s'il est partiel).
5. Écris le client : des lignes `lire CLE` ou `ecrire CLE VALEUR AVEC ESPACES`.
```
ecrire chat le chat noir
ok
lire chat
ok le chat noir
lire chien
absent
```
6. Lance deux clients : le second est bloqué. Passe à **un thread détaché par client**. Comment transmettre le descripteur ?
7. Protège le dictionnaire. Attention au bug du TD10 bis, ex. 2, question 6.
8. Coupe un client avec Ctrl-C au mauvais moment : le serveur peut mourir de SIGPIPE. Ajoute `signal(SIGPIPE, SIG_IGN)` et teste `write`.
9. Vérifie avec ThreadSanitizer : recompile avec `-fsanitize=thread`, lance 3 clients qui écrivent et lisent les mêmes clés. Aucun avertissement attendu.

## Exercice 2 : salon de discussion
Serveur TCP, port **7778**, **sans thread** : un seul processus et `poll`. Ce qu'envoie un client est recopié à tous les **autres**. 20 clients au plus. Pour tester : plusieurs `socat - tcp:127.0.0.1:7778`.

1. Que mets-tu dans la case 0 du tableau de `struct pollfd` ? Comment représenter une place libre ?
2. Quand accepter un nouveau client : avant ou après le traitement des autres ? Pourquoi ?
3. Que faire quand `read` renvoie 0 ?
4. (Bonus) La première ligne d'un client est son pseudo. Les messages suivants sont précédés de `pseudo: `. Pourquoi faut-il alors garder un tampon **par client** ?
