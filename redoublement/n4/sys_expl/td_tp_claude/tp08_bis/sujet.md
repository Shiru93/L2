# TP8 bis : couche transport, sur une seule machine

> Miroir du **TP8** · résumé §8 · sur machine · 1 h 15 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 8](../cours/cours08.md)

Tout se fait **en local**, avec plusieurs terminaux. Note tes **prédictions** avant chaque commande.


## Exercice 1 : l'interface lo
1. `ip -br address show lo`. Quelles adresses, v4 et v6 ? Que signifie `/8` ? Combien d'adresses IPv4 sont donc locales ?
2. `ip link show lo`. Quelle adresse MAC ? Compare avec une autre interface.

## Exercice 2 : les ports
1. Dans `/etc/services`, trouve les ports de `domain`, `https` et `ntp`, avec leur protocole de transport : `awk '$1 == "domain"' /etc/services`.
2. `cat /proc/sys/net/ipv4/ip_local_port_range`. À quoi servent ces ports ?
3. Lance `socat tcp-listen:80 -` sans être root. Prédis, puis explique.

## Exercice 3 : UDP
1. Terminal 1 : `socat -u udp-recv:4000 -`. Terminal 2 : `ss -uln | grep 4000`. Que signifie `0.0.0.0` ?
2. Terminal 2 : `printf 'salut' | socat - udp-send:127.5.5.5:4000`. Le message arrive-t-il ?
3. Relance le récepteur avec `bind=127.0.0.1`. Recommence vers 127.5.5.5. Et maintenant ?
4. Remplace `-` par `- | od -An -tx1` dans le récepteur. Quels octets pour `salut` ? Où est le `'\0'` ?
5. Personne n'écoute sur le port 4999. Compare `printf x | socat - udp-send:127.0.0.1:4999` et `printf x | socat - udp:127.0.0.1:4999`. Qui détecte le problème, et pourquoi une seule des deux commandes l'affiche ?
6. Deux récepteurs sur le **même** port et la même adresse : possible ? Et avec deux adresses 127.x différentes ?

## Exercice 4 : TCP
1. `socat - tcp:127.0.0.1:4999` sans serveur. Quelle erreur ? Compare avec UDP.
2. Terminal 1 : `socat tcp-listen:4001,bind=127.0.0.1 -`. `ss -tln | grep 4001` : quel état ?
3. Terminal 2 : `socat - tcp:127.0.0.1:4001`. Terminal 3 : `ss -tn | grep 4001`. Pourquoi **deux** lignes ? Quel port est éphémère ?
4. Un troisième terminal se connecte aussi. Que se passe-t-il ? (Regarde l'aide de l'option `fork` de socat.)
5. Ctrl-D dans le terminal 2, puis vite `ss -tan | grep 4001`. Quels états vois-tu ?

## Exercice 5 : synthèse
Remplis sans regarder le cours :

| | UDP | TCP |
|---|---|---|
| connexion avant d'envoyer | | |
| ordre garanti | | |
| pertes réparées | | |
| limites de messages conservées | | |
| appel côté serveur pour répondre au bon client | | |
