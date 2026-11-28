# Admin système : flashcards des §1-4

81 cartes simples + 3 cartes à trous, tirées de `cours_administration_systeme.md` §1 à §4.

| # | Question | Réponse | Source |
|---|---|---|---|
| 1 | Le shell est simultanément combien de choses (rôles) ? | 3 : interface noyau, REPL, langage de script | §1 Le Shell |
| 2 | Pourquoi « shell » (coquille) comme interface noyau ? | C'est une coquille qui entoure le noyau (kernel), comme dans une noix | §1 Le Shell |
| 3 | Que signifie REPL ? | Read–Eval–Print Loop : interpréteur de commandes interactif | §1 Le Shell |
| 4 | Quel sigle désigne une Read–Eval–Print Loop ? | REPL | §1 Le Shell |
| 5 | Quelle ligne commence un script shell bash ? | #!/bin/bash | §1 Le Shell |
| 6 | Cite 3 variantes de shell données par le cours. | Par ex. bash, zsh, dash (aussi ksh, csh, busybox ash) | §1 Le Shell |
| 7 | D'où vient le nom tar ? | Tape ARchiver | §1 Pourquoi l'anglais |
| 8 | D'où vient le nom /etc ? | Editable Text Config. | §1 Pourquoi l'anglais |
| 9 | D'où vient le nom /usr ? | UNIX System Resources | §1 Pourquoi l'anglais |
| 10 | D'où vient le nom lsblk ? | LiSt BLocK devices | §1 Pourquoi l'anglais |
| 11 | D'où vient le nom mkfs ? | MaKe FileSystem | §1 Pourquoi l'anglais |
| 12 | D'où vient le nom pwd ? | Print Working Dir. | §1 Pourquoi l'anglais |
| 13 | Quel est le remplaçant de CHS ? | LBA | §1 Évolutions |
| 14 | Quel est le remplaçant de MBR ? | GPT | §1 Évolutions |
| 15 | Quel est le remplaçant de BIOS ? | UEFI | §1 Évolutions |
| 16 | Quel est le remplaçant de sysV init ? | systemd | §1 Évolutions |
| 17 | Quels outils remplacent ifconfig/netstat ? | ip/ss | §1 Évolutions |
| 18 | Quel est le remplaçant d'iptables ? | nftables | §1 Évolutions |
| 19 | Quel encodage remplace ISO-8859 ? | UTF-8 | §1 Évolutions |
| 20 | Commande pour le manuel de passwd en section 5 ? | man 5 passwd | §2 Usage de base |
| 21 | Commande pour chercher un mot clef dans les manuels ? | man -k <mot_clef> (= apropos) | §2 Usage de base |
| 22 | À quoi sert man -a random ? | Afficher toutes les sections disponibles pour random | §2 Usage de base |
| 23 | Section 1 du manuel ? | Programmes exécutables | §2 Sections |
| 24 | Section 2 du manuel ? | Appels système | §2 Sections |
| 25 | Section 3 du manuel ? | Bibliothèques | §2 Sections |
| 26 | Section 4 du manuel ? | Fichiers spéciaux (/dev/) | §2 Sections |
| 27 | Section 5 du manuel ? | Fichiers de configuration | §2 Sections |
| 28 | Section 7 du manuel ? | Notions générales | §2 Sections |
| 29 | Section 8 du manuel ? | Commandes root | §2 Sections |
| 30 | Dans quelle section du manuel sont les fichiers de configuration ? | 5 | §2 Sections |
| 31 | Dans quelle section du manuel sont les appels système ? | 2 | §2 Sections |
| 32 | Différence entre man passwd et man 5 passwd ? | Section 1 : la commande passwd · section 5 : le fichier de configuration passwd | §2 Astuce examen |
| 33 | Dans less, aller au début / à la fin ? | g / G | §2 Navigation dans less |
| 34 | Dans less, rechercher un motif ? | /motif | §2 Navigation dans less |
| 35 | Dans less, occurrence suivante / précédente ? | n / N | §2 Navigation dans less |
| 36 | Combien de couches dans le modèle de l'arborescence ? | 4 | §3 Modèle en 4 couches |
| 37 | Couche 1 du modèle ? | Arborescence (navigation, liens, droits) | §3 Modèle en 4 couches |
| 38 | Couche 2 du modèle ? | Filesystem (inodes, montage) | §3 Modèle en 4 couches |
| 39 | Couche 3 du modèle ? | Block devices (disques, partitions, LVM, LUKS) | §3 Modèle en 4 couches |
| 40 | Couche 4 du modèle ? | Matériel (le disque physique réel) | §3 Modèle en 4 couches |
| 41 | À quelle couche appartiennent mkfs, mount, stat, df ? | Couche 2 — Filesystem | §3 Modèle en 4 couches |
| 42 | À quelle couche appartiennent lsblk, parted, cryptsetup ? | Couche 3 — Block devices | §3 Modèle en 4 couches |
| 43 | Quelle page de manuel décrit la hiérarchie des répertoires (FHS) ? | man 7 hier (ou man 7 file-hierarchy) | §3 FHS |
| 44 | Contenu de /etc ? | Fichiers de configuration système | §3 FHS |
| 45 | Où sont les fichiers de configuration système ? | /etc | §3 FHS |
| 46 | Contenu de /home ? | Répertoires personnels des utilisateurs | §3 FHS |
| 47 | Où est le HOME de root ? | /root | §3 FHS |
| 48 | Contenu de /dev ? | Fichiers de périphériques | §3 FHS |
| 49 | Contenu de /run ? | Sockets, PID files (volatil) | §3 FHS |
| 50 | Contenu de /var ? | Données variables (logs, mail…) | §3 FHS |
| 51 | Contenu de /proc ? | Pseudo-fs, infos processus | §3 FHS |
| 52 | Par quoi commence un chemin absolu ? | Par / | §3 Chemins |
| 53 | Que désignent . , .. et ~ ? | . = répertoire courant, .. = parent, ~ = HOME de l'user | §3 Chemins |
| 54 | Commande pour trouver les fichiers réguliers vides sous le répertoire courant ? | find . -type f -empty | §3 Commandes de navigation |
| 55 | Commande pour trouver sous /home les fichiers modifiables par « other » ? | find /home -perm /o+w | §3 Commandes de navigation |
| 56 | Commande pour chercher les fichiers .log sous /var ? | find /var -name "*.log" | §3 Commandes de navigation |
| 57 | Combien de types de fichiers Unix dans le cours ? | 7 | §4 Les 7 types |
| 58 | Type de fichier noté - dans ls -l ? | Fichier régulier | §4 Les 7 types |
| 59 | Type de fichier noté d ? | Répertoire | §4 Les 7 types |
| 60 | Type de fichier noté l ? | Lien symbolique | §4 Les 7 types |
| 61 | Type de fichier noté p ? | Tube nommé (IPC unidirectionnel) | §4 Les 7 types |
| 62 | Type de fichier noté s ? | Socket (IPC bidirectionnel) | §4 Les 7 types |
| 63 | Type de fichier noté b ? | Périphérique bloc (disque, partition, clef USB…) | §4 Les 7 types |
| 64 | Type de fichier noté c ? | Périphérique caractère (souris, terminal, mémoire…) | §4 Les 7 types |
| 65 | Lettre de type d'un périphérique bloc ? | b | §4 Les 7 types |
| 66 | Lettre de type d'un tube nommé ? | p | §4 Les 7 types |
| 67 | Différence tube nommé / socket ? | Tube nommé : IPC unidirectionnel · socket : IPC bidirectionnel | §4 Les 7 types |
| 68 | Que contient un répertoire ? | Des paires (nom, inode) | §4 Les 7 types |
| 69 | Comportement de /dev/null ? | Absorbe tout ce qu'on lui écrit | §4 /dev/ |
| 70 | Comportement de /dev/zero ? | Génère des octets nuls à l'infini | §4 /dev/ |
| 71 | Comportement de /dev/full ? | Simule un disque plein | §4 /dev/ |
| 72 | Différence /dev/random et /dev/urandom ? | random : entropie matérielle · urandom : pseudo-aléatoire, plus rapide | §4 /dev/ |
| 73 | Que contient un lien symbolique ? | Un chemin (pointeur vers un chemin, comme un raccourci) | §4 Liens |
| 74 | Que devient un lien symbolique si sa cible est supprimée ? | Un lien cassé (broken link) | §4 Liens |
| 75 | Vers quoi pointe un lien physique ? | Le même inode (nouvelle entrée de répertoire) | §4 Liens |
| 76 | Quand un fichier avec des liens physiques est-il vraiment supprimé ? | Quand son nombre de liens tombe à 0 | §4 Liens |
| 77 | cp source dest : quel inode a dest ? | Un nouvel inode (copie) | §4 Examen |
| 78 | Deux commandes pour créer un lien physique ? | cp -l ou ln | §4 Examen |
| 79 | Commande pour créer un lien symbolique ? | ln -s | §4 Examen |
| 80 | Commande pour afficher la cible d'un lien symbolique ? | readlink lien | §4 Liens |
| 81 | Comment file détermine le type d'un fichier ? | Par magic number | §4 Liens |
| 82 | Il est plus important de comprendre les [concepts] que la [syntaxe] d'un outil particulier. | *(carte à trous)* | §1 Principe fondamental |
| 83 | Sous Unix, presque tout est [fichier]. | *(carte à trous)* | §4 |
| 84 | ln -s crée un nouveau fichier de type [l] ; ln crée une entrée vers le [même inode]. | *(carte à trous)* | §4 Examen |

## Import dans Anki

Fichier → Importer, séparateur **Tabulation**. Premier bloc en type **Basique**, second en type **Texte à trous** (Cloze).

```
Le shell est simultanément combien de choses (rôles) ?	3 : interface noyau, REPL, langage de script	§1 Le Shell
Pourquoi « shell » (coquille) comme interface noyau ?	C'est une coquille qui entoure le noyau (kernel), comme dans une noix	§1 Le Shell
Que signifie REPL ?	Read–Eval–Print Loop : interpréteur de commandes interactif	§1 Le Shell
Quel sigle désigne une Read–Eval–Print Loop ?	REPL	§1 Le Shell
Quelle ligne commence un script shell bash ?	#!/bin/bash	§1 Le Shell
Cite 3 variantes de shell données par le cours.	Par ex. bash, zsh, dash (aussi ksh, csh, busybox ash)	§1 Le Shell
D'où vient le nom tar ?	Tape ARchiver	§1 Pourquoi l'anglais
D'où vient le nom /etc ?	Editable Text Config.	§1 Pourquoi l'anglais
D'où vient le nom /usr ?	UNIX System Resources	§1 Pourquoi l'anglais
D'où vient le nom lsblk ?	LiSt BLocK devices	§1 Pourquoi l'anglais
D'où vient le nom mkfs ?	MaKe FileSystem	§1 Pourquoi l'anglais
D'où vient le nom pwd ?	Print Working Dir.	§1 Pourquoi l'anglais
Quel est le remplaçant de CHS ?	LBA	§1 Évolutions
Quel est le remplaçant de MBR ?	GPT	§1 Évolutions
Quel est le remplaçant de BIOS ?	UEFI	§1 Évolutions
Quel est le remplaçant de sysV init ?	systemd	§1 Évolutions
Quels outils remplacent ifconfig/netstat ?	ip/ss	§1 Évolutions
Quel est le remplaçant d'iptables ?	nftables	§1 Évolutions
Quel encodage remplace ISO-8859 ?	UTF-8	§1 Évolutions
Commande pour le manuel de passwd en section 5 ?	man 5 passwd	§2 Usage de base
Commande pour chercher un mot clef dans les manuels ?	man -k <mot_clef> (= apropos)	§2 Usage de base
À quoi sert man -a random ?	Afficher toutes les sections disponibles pour random	§2 Usage de base
Section 1 du manuel ?	Programmes exécutables	§2 Sections
Section 2 du manuel ?	Appels système	§2 Sections
Section 3 du manuel ?	Bibliothèques	§2 Sections
Section 4 du manuel ?	Fichiers spéciaux (/dev/)	§2 Sections
Section 5 du manuel ?	Fichiers de configuration	§2 Sections
Section 7 du manuel ?	Notions générales	§2 Sections
Section 8 du manuel ?	Commandes root	§2 Sections
Dans quelle section du manuel sont les fichiers de configuration ?	5	§2 Sections
Dans quelle section du manuel sont les appels système ?	2	§2 Sections
Différence entre man passwd et man 5 passwd ?	Section 1 : la commande passwd · section 5 : le fichier de configuration passwd	§2 Astuce examen
Dans less, aller au début / à la fin ?	g / G	§2 Navigation dans less
Dans less, rechercher un motif ?	/motif	§2 Navigation dans less
Dans less, occurrence suivante / précédente ?	n / N	§2 Navigation dans less
Combien de couches dans le modèle de l'arborescence ?	4	§3 Modèle en 4 couches
Couche 1 du modèle ?	Arborescence (navigation, liens, droits)	§3 Modèle en 4 couches
Couche 2 du modèle ?	Filesystem (inodes, montage)	§3 Modèle en 4 couches
Couche 3 du modèle ?	Block devices (disques, partitions, LVM, LUKS)	§3 Modèle en 4 couches
Couche 4 du modèle ?	Matériel (le disque physique réel)	§3 Modèle en 4 couches
À quelle couche appartiennent mkfs, mount, stat, df ?	Couche 2 — Filesystem	§3 Modèle en 4 couches
À quelle couche appartiennent lsblk, parted, cryptsetup ?	Couche 3 — Block devices	§3 Modèle en 4 couches
Quelle page de manuel décrit la hiérarchie des répertoires (FHS) ?	man 7 hier (ou man 7 file-hierarchy)	§3 FHS
Contenu de /etc ?	Fichiers de configuration système	§3 FHS
Où sont les fichiers de configuration système ?	/etc	§3 FHS
Contenu de /home ?	Répertoires personnels des utilisateurs	§3 FHS
Où est le HOME de root ?	/root	§3 FHS
Contenu de /dev ?	Fichiers de périphériques	§3 FHS
Contenu de /run ?	Sockets, PID files (volatil)	§3 FHS
Contenu de /var ?	Données variables (logs, mail…)	§3 FHS
Contenu de /proc ?	Pseudo-fs, infos processus	§3 FHS
Par quoi commence un chemin absolu ?	Par /	§3 Chemins
Que désignent . , .. et ~ ?	. = répertoire courant, .. = parent, ~ = HOME de l'user	§3 Chemins
Commande pour trouver les fichiers réguliers vides sous le répertoire courant ?	find . -type f -empty	§3 Commandes de navigation
Commande pour trouver sous /home les fichiers modifiables par « other » ?	find /home -perm /o+w	§3 Commandes de navigation
Commande pour chercher les fichiers .log sous /var ?	find /var -name "*.log"	§3 Commandes de navigation
Combien de types de fichiers Unix dans le cours ?	7	§4 Les 7 types
Type de fichier noté - dans ls -l ?	Fichier régulier	§4 Les 7 types
Type de fichier noté d ?	Répertoire	§4 Les 7 types
Type de fichier noté l ?	Lien symbolique	§4 Les 7 types
Type de fichier noté p ?	Tube nommé (IPC unidirectionnel)	§4 Les 7 types
Type de fichier noté s ?	Socket (IPC bidirectionnel)	§4 Les 7 types
Type de fichier noté b ?	Périphérique bloc (disque, partition, clef USB…)	§4 Les 7 types
Type de fichier noté c ?	Périphérique caractère (souris, terminal, mémoire…)	§4 Les 7 types
Lettre de type d'un périphérique bloc ?	b	§4 Les 7 types
Lettre de type d'un tube nommé ?	p	§4 Les 7 types
Différence tube nommé / socket ?	Tube nommé : IPC unidirectionnel · socket : IPC bidirectionnel	§4 Les 7 types
Que contient un répertoire ?	Des paires (nom, inode)	§4 Les 7 types
Comportement de /dev/null ?	Absorbe tout ce qu'on lui écrit	§4 /dev/
Comportement de /dev/zero ?	Génère des octets nuls à l'infini	§4 /dev/
Comportement de /dev/full ?	Simule un disque plein	§4 /dev/
Différence /dev/random et /dev/urandom ?	random : entropie matérielle · urandom : pseudo-aléatoire, plus rapide	§4 /dev/
Que contient un lien symbolique ?	Un chemin (pointeur vers un chemin, comme un raccourci)	§4 Liens
Que devient un lien symbolique si sa cible est supprimée ?	Un lien cassé (broken link)	§4 Liens
Vers quoi pointe un lien physique ?	Le même inode (nouvelle entrée de répertoire)	§4 Liens
Quand un fichier avec des liens physiques est-il vraiment supprimé ?	Quand son nombre de liens tombe à 0	§4 Liens
cp source dest : quel inode a dest ?	Un nouvel inode (copie)	§4 Examen
Deux commandes pour créer un lien physique ?	cp -l ou ln	§4 Examen
Commande pour créer un lien symbolique ?	ln -s	§4 Examen
Commande pour afficher la cible d'un lien symbolique ?	readlink lien	§4 Liens
Comment file détermine le type d'un fichier ?	Par magic number	§4 Liens
```

```
Il est plus important de comprendre les {{c1::concepts}} que la {{c2::syntaxe}} d'un outil particulier.	§1 Principe fondamental
Sous Unix, presque tout est {{c1::fichier}}.	§4
ln -s crée un nouveau fichier de type {{c1::l}} ; ln crée une entrée vers le {{c2::même inode}}.	§4 Examen
```

## Ce que le matériel ne dit pas

- **La section 6 du manuel** n'apparaît pas dans le tableau des sections (il passe de 5 à 7).
- **`/tmp` et `/usr`** : le cours les liste sans rien en dire de plus que « temporaires » et « UNIX System Resources ». Je n'ai donc pas fait de carte sur ce qu'ils contiennent.
- **« Inode »** est utilisé ici mais défini seulement au §6 : cartes à venir avec les §5-7.
- Ce `.md` est un **résumé généré** à partir des documents du cours 2025-2026 (dernière ligne du fichier). Pour le détail, vois les PDF : `08-10-2025/CM/slides.arborescence.pdf`, `25-09-2025/CM/demo.man.pdf`, `25-09-2025/CM/slides.introduction_sysadmin.pdf`.
