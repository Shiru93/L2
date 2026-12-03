# TP9 bis : UDP et protocoles applicatifs

> Miroir du **TP9** · résumé §8 · sur machine · 2 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 9](../cours/cours09.md)

Compiler avec `gcc -Wall -Wvla -std=gnu99 -g -pthread prog.c -o prog`. **Teste tous les appels système.**


## Exercice 1 : le protocole CALC
Au-dessus d'UDP, port **5454** ([calc.h](squelettes/calc.h)).
- Requête, 9 octets : opérateur ASCII (1), a (4), b (4), entiers non signés en ordre réseau.
- Réponse, 5 octets : statut (1), résultat (4, ordre réseau, 0 en cas d'erreur).
- Statuts : 0 ok, 1 opérateur inconnu, 2 division par zéro, 3 message de mauvaise taille.

1. Écris en hexadécimal la requête `3 + 4` et sa réponse.
2. Écris `serveur_calc.c`, en boucle infinie. Une erreur de `recvfrom` ne doit **pas** l'arrêter.
3. Teste-le **avant** d'écrire le client :
```bash
printf '+\0\0\0\3\0\0\0\4' | socat -t1 - udp:127.0.0.1:5454 | od -An -tx1
printf 'x' | socat -t1 - udp:127.0.0.1:5454 | od -An -tx1
```
4. Pourquoi recevoir dans un tampon de **10** octets, et pas 9 ?
5. Écris `client_calc.c` (`./client_calc 127.0.0.1`), qui lit `a op b` jusqu'à une saisie invalide.
6. Arrête le serveur et relance le client : il attend pour toujours. Avec `poll`, attends 1 seconde, réessaie 3 fois, puis affiche `pas de réponse`.
7. `2 - 3` donne 4294967295. Pourquoi ? Est-ce au client ou au serveur de changer quelque chose ?

## Exercice 2 : le protocole RAPPEL
Port **5455**. Le client envoie un délai en secondes (2 octets, ordre réseau), suivi d'un texte de 200 octets au plus, sans `'\0'`. Le serveur renvoie le texte **après** ce délai.

1. Écris une version sans thread. Lance deux clients, délais 5 puis 1 : quel est le problème ?
2. Écris la version avec **un thread détaché par requête**, qui utilise tous la même socket.
3. Quelles informations donner au thread ? Pourquoi une structure **sur le tas**, et une **par requête** ?
4. Qui libère cette structure ?
5. Le client accepte plusieurs couples, et reçoit les textes dans l'ordre des délais :
```
$ ./client_rappel 127.0.0.1 2 deux 1 un 0 zero
zero
un
deux
```
6. Comment afficher un texte reçu **sans** `'\0'` ? (Regarde `%.*s` dans `man 3 printf`.)
7. (Bonus) Un client pourrait demander 65535 secondes mille fois. Que se passe-t-il sur le serveur ? Propose une limite.
