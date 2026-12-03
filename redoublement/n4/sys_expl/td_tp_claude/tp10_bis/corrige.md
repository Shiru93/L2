# TP10 bis : corrigé

1. [serveur_dico.c](corrige/serveur_dico.c), [client_dico.c](corrige/client_dico.c). Testés avec 4 clients simultanés, et avec ThreadSanitizer (0 avertissement).
   - `SO_REUSEADDR` évite `Address already in use` pendant que d'anciennes connexions sont en TIME-WAIT.
   - Si le test en morceaux échoue : tu as utilisé `read` au lieu d'`exact_read`.
   - Le descripteur passe par un `int` **sur le tas**, libéré par le thread. L'adresse d'une variable de `main` serait réécrite à l'`accept` suivant.
   - `chercher` renvoie une **copie** (`strdup`), faite sous mutex. L'envoi se fait hors mutex.
   - Opération inconnue : on répond `invalide` et on ferme, car on ne sait plus où commence la suite. Réponse attendue au test `printf '\11\1a'` : `02 00 00`.
   - Limite : une valeur contenant un octet nul serait coupée, car on utilise `strlen`. Il faudrait stocker la longueur.
2. [salon.c](corrige/salon.c).
   - Case 0 : la socket d'écoute. Place libre : `fd = -1`, ignorée par `poll`.
   - On accepte **en dernier** : sinon on lirait un `revents` qui ne correspond pas au nouveau client.
   - `read` = 0 : fermer et remettre `fd = -1`.
   - Bonus : TCP ne garde pas les lignes ; une ligne peut arriver en plusieurs `read`, il faut garder le début reçu de chaque client.
