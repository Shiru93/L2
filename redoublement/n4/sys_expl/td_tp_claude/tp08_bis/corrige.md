# TP8 bis : corrigé

1. `127.0.0.1/8` et `::1/128`. `/8` : les 8 premiers bits sont fixés, donc 2²⁴ adresses, toutes locales. MAC de lo : `00:00:00:00:00:00` (il n'y a pas de carte).
2. `domain` 53 (UDP et TCP), `https` 443, `ntp` 123 (UDP). `32768 60999` sur ta machine : ports **éphémères**, donnés aux clients. Port 80 : `Permission denied`, les ports < 1024 sont réservés à root.
3. `0.0.0.0` : toutes les adresses locales, donc 127.5.5.5 arrive. Avec `bind=127.0.0.1`, il **n'arrive plus**. `73 61 6c 75 74`, pas de `'\0'` : `printf` n'en envoie pas. Port 4999 : le **noyau** répond par un message ICMP « port inaccessible ». Il n'est signalé au programme que si la socket UDP est *connectée* (`udp:`, `Connection refused`) ; avec `udp-send`, on ne voit **rien**. À distance, cet ICMP peut aussi être perdu. Même port et même adresse : `Address already in use` ; adresses différentes : possible.
4. `Connection refused` **dès la connexion** en TCP. État `LISTEN`. Deux lignes, car les **deux** extrémités sont sur ta machine ; le port éphémère est celui du client. Sans `fork`, socat cesse d'écouter après la première connexion : le troisième est refusé. États : `FIN-WAIT-2`, `CLOSE-WAIT`, puis `TIME-WAIT` selon le moment.
5. UDP : non, non, non, **oui**, `recvfrom`/`sendto` avec l'adresse. TCP : oui, oui, oui, **non** (flux), la socket renvoyée par `accept`.
