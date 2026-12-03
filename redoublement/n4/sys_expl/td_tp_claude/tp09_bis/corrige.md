# TP9 bis : corrigé

1. [serveur_calc.c](corrige/serveur_calc.c), [client_calc.c](corrige/client_calc.c).
   - Requête : `2b 00 00 00 03 00 00 00 04`. Réponse : `00 00 00 00 07`.
   - Un octet de plus permet de **détecter** un message trop long : UDP coupe sans prévenir ce qui dépasse du tampon.
   - `sl` est remis à `sizeof(clt)` à chaque tour, car `recvfrom` le modifie.
   - 2 − 3 : le calcul se fait modulo 2³². Le **protocole** dit « non signé », donc serveur et client devraient changer **ensemble**.
   - Limite : après un renvoi, une réponse en retard peut être prise pour la suivante. Il faudrait un numéro de requête (TD9 bis, ex. 1).
2. [serveur_rappel.c](corrige/serveur_rappel.c), [client_rappel.c](corrige/client_rappel.c), 2,0 s mesurées pour les délais 2, 1, 0.
   - Sans thread, le client à 1 s attend les 5 s du premier.
   - Le thread a besoin de : socket, adresse du client et sa taille, délai, texte et sa taille.
   - Une variable locale de `main` serait **réécrite** par la requête suivante. C'est le thread qui fait `free`.
   - Bonus : des milliers de threads endormis. On borne le délai et le nombre de rappels en attente (sous mutex, ou `sem_trywait`).
