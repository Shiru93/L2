# Admin système : flashcards des §1-4

Tirées de `cours_administration_systeme.md`, §1 à §4 (shell, manuel, arborescence, types de fichiers).

**84 cartes.** Lis la question, réponds dans ta tête, puis clique dessus pour voir la réponse.

| Section | Cartes |
|---|---|
| [§1 Introduction et shell](#1-introduction-et-shell) | 20 |
| [§2 Le manuel (man)](#2-le-manuel-man) | 16 |
| [§3 Arborescence des répertoires](#3-arborescence-des-répertoires) | 21 |
| [§4 Types de fichiers Unix](#4-types-de-fichiers-unix) | 27 |


---

## §1 Introduction et shell


### Le Shell

<details><summary><b>1.</b> Le shell est simultanément combien de choses (rôles) ?</summary>

> 3 : interface noyau, REPL, langage de script

</details>

<details><summary><b>2.</b> Pourquoi « shell » (coquille) comme interface noyau ?</summary>

> C'est une coquille qui entoure le noyau (kernel), comme dans une noix

</details>

<details><summary><b>3.</b> Que signifie REPL ?</summary>

> Read–Eval–Print Loop : interpréteur de commandes interactif

</details>

<details><summary><b>4.</b> Quel sigle désigne une Read–Eval–Print Loop ?</summary>

> REPL

</details>

<details><summary><b>5.</b> Quelle ligne commence un script shell bash ?</summary>

> #!/bin/bash

</details>

<details><summary><b>6.</b> Cite 3 variantes de shell données par le cours.</summary>

> Par ex. bash, zsh, dash (aussi ksh, csh, busybox ash)

</details>


### Pourquoi l'anglais

<details><summary><b>7.</b> D'où vient le nom tar ?</summary>

> Tape ARchiver

</details>

<details><summary><b>8.</b> D'où vient le nom /etc ?</summary>

> Editable Text Config.

</details>

<details><summary><b>9.</b> D'où vient le nom /usr ?</summary>

> UNIX System Resources

</details>

<details><summary><b>10.</b> D'où vient le nom lsblk ?</summary>

> LiSt BLocK devices

</details>

<details><summary><b>11.</b> D'où vient le nom mkfs ?</summary>

> MaKe FileSystem

</details>

<details><summary><b>12.</b> D'où vient le nom pwd ?</summary>

> Print Working Dir.

</details>


### Évolutions

<details><summary><b>13.</b> Quel est le remplaçant de CHS ?</summary>

> LBA

</details>

<details><summary><b>14.</b> Quel est le remplaçant de MBR ?</summary>

> GPT

</details>

<details><summary><b>15.</b> Quel est le remplaçant de BIOS ?</summary>

> UEFI

</details>

<details><summary><b>16.</b> Quel est le remplaçant de sysV init ?</summary>

> systemd

</details>

<details><summary><b>17.</b> Quels outils remplacent ifconfig/netstat ?</summary>

> ip/ss

</details>

<details><summary><b>18.</b> Quel est le remplaçant d'iptables ?</summary>

> nftables

</details>

<details><summary><b>19.</b> Quel encodage remplace ISO-8859 ?</summary>

> UTF-8

</details>


### Principe fondamental

<details><summary><b>20.</b> <i>Complète :</i> Il est plus important de comprendre les <code>_____</code> que la <code>_____</code> d'un outil particulier.</summary>

> Il est plus important de comprendre les **concepts** que la **syntaxe** d'un outil particulier.

</details>


---

## §2 Le manuel (man)


### Usage de base

<details><summary><b>21.</b> Commande pour le manuel de passwd en section 5 ?</summary>

> man 5 passwd

</details>

<details><summary><b>22.</b> Commande pour chercher un mot clef dans les manuels ?</summary>

> man -k &lt;mot_clef&gt; (= apropos)

</details>

<details><summary><b>23.</b> À quoi sert man -a random ?</summary>

> Afficher toutes les sections disponibles pour random

</details>


### Sections

<details><summary><b>24.</b> Section 1 du manuel ?</summary>

> Programmes exécutables

</details>

<details><summary><b>25.</b> Section 2 du manuel ?</summary>

> Appels système

</details>

<details><summary><b>26.</b> Section 3 du manuel ?</summary>

> Bibliothèques

</details>

<details><summary><b>27.</b> Section 4 du manuel ?</summary>

> Fichiers spéciaux (/dev/)

</details>

<details><summary><b>28.</b> Section 5 du manuel ?</summary>

> Fichiers de configuration

</details>

<details><summary><b>29.</b> Section 7 du manuel ?</summary>

> Notions générales

</details>

<details><summary><b>30.</b> Section 8 du manuel ?</summary>

> Commandes root

</details>

<details><summary><b>31.</b> Dans quelle section du manuel sont les fichiers de configuration ?</summary>

> 5

</details>

<details><summary><b>32.</b> Dans quelle section du manuel sont les appels système ?</summary>

> 2

</details>


### Astuce examen

<details><summary><b>33.</b> Différence entre man passwd et man 5 passwd ?</summary>

> Section 1 : la commande passwd · section 5 : le fichier de configuration passwd

</details>


### Navigation dans less

<details><summary><b>34.</b> Dans less, aller au début / à la fin ?</summary>

> g / G

</details>

<details><summary><b>35.</b> Dans less, rechercher un motif ?</summary>

> /motif

</details>

<details><summary><b>36.</b> Dans less, occurrence suivante / précédente ?</summary>

> n / N

</details>


---

## §3 Arborescence des répertoires


### Modèle en 4 couches

<details><summary><b>37.</b> Combien de couches dans le modèle de l'arborescence ?</summary>

> 4

</details>

<details><summary><b>38.</b> Couche 1 du modèle ?</summary>

> Arborescence (navigation, liens, droits)

</details>

<details><summary><b>39.</b> Couche 2 du modèle ?</summary>

> Filesystem (inodes, montage)

</details>

<details><summary><b>40.</b> Couche 3 du modèle ?</summary>

> Block devices (disques, partitions, LVM, LUKS)

</details>

<details><summary><b>41.</b> Couche 4 du modèle ?</summary>

> Matériel (le disque physique réel)

</details>

<details><summary><b>42.</b> À quelle couche appartiennent mkfs, mount, stat, df ?</summary>

> Couche 2 — Filesystem

</details>

<details><summary><b>43.</b> À quelle couche appartiennent lsblk, parted, cryptsetup ?</summary>

> Couche 3 — Block devices

</details>


### FHS

<details><summary><b>44.</b> Quelle page de manuel décrit la hiérarchie des répertoires (FHS) ?</summary>

> man 7 hier (ou man 7 file-hierarchy)

</details>

<details><summary><b>45.</b> Contenu de /etc ?</summary>

> Fichiers de configuration système

</details>

<details><summary><b>46.</b> Où sont les fichiers de configuration système ?</summary>

> /etc

</details>

<details><summary><b>47.</b> Contenu de /home ?</summary>

> Répertoires personnels des utilisateurs

</details>

<details><summary><b>48.</b> Où est le HOME de root ?</summary>

> /root

</details>

<details><summary><b>49.</b> Contenu de /dev ?</summary>

> Fichiers de périphériques

</details>

<details><summary><b>50.</b> Contenu de /run ?</summary>

> Sockets, PID files (volatil)

</details>

<details><summary><b>51.</b> Contenu de /var ?</summary>

> Données variables (logs, mail…)

</details>

<details><summary><b>52.</b> Contenu de /proc ?</summary>

> Pseudo-fs, infos processus

</details>


### Chemins

<details><summary><b>53.</b> Par quoi commence un chemin absolu ?</summary>

> Par /

</details>

<details><summary><b>54.</b> Que désignent . , .. et ~ ?</summary>

> . = répertoire courant, .. = parent, ~ = HOME de l'user

</details>


### Commandes de navigation

<details><summary><b>55.</b> Commande pour trouver les fichiers réguliers vides sous le répertoire courant ?</summary>

> find . -type f -empty

</details>

<details><summary><b>56.</b> Commande pour trouver sous /home les fichiers modifiables par « other » ?</summary>

> find /home -perm /o+w

</details>

<details><summary><b>57.</b> Commande pour chercher les fichiers .log sous /var ?</summary>

> find /var -name "*.log"

</details>


---

## §4 Types de fichiers Unix


### Les 7 types

<details><summary><b>58.</b> Combien de types de fichiers Unix dans le cours ?</summary>

> 7

</details>

<details><summary><b>59.</b> Type de fichier noté - dans ls -l ?</summary>

> Fichier régulier

</details>

<details><summary><b>60.</b> Type de fichier noté d ?</summary>

> Répertoire

</details>

<details><summary><b>61.</b> Type de fichier noté l ?</summary>

> Lien symbolique

</details>

<details><summary><b>62.</b> Type de fichier noté p ?</summary>

> Tube nommé (IPC unidirectionnel)

</details>

<details><summary><b>63.</b> Type de fichier noté s ?</summary>

> Socket (IPC bidirectionnel)

</details>

<details><summary><b>64.</b> Type de fichier noté b ?</summary>

> Périphérique bloc (disque, partition, clef USB…)

</details>

<details><summary><b>65.</b> Type de fichier noté c ?</summary>

> Périphérique caractère (souris, terminal, mémoire…)

</details>

<details><summary><b>66.</b> Lettre de type d'un périphérique bloc ?</summary>

> b

</details>

<details><summary><b>67.</b> Lettre de type d'un tube nommé ?</summary>

> p

</details>

<details><summary><b>68.</b> Différence tube nommé / socket ?</summary>

> Tube nommé : IPC unidirectionnel · socket : IPC bidirectionnel

</details>

<details><summary><b>69.</b> Que contient un répertoire ?</summary>

> Des paires (nom, inode)

</details>


### /dev/

<details><summary><b>70.</b> Comportement de /dev/null ?</summary>

> Absorbe tout ce qu'on lui écrit

</details>

<details><summary><b>71.</b> Comportement de /dev/zero ?</summary>

> Génère des octets nuls à l'infini

</details>

<details><summary><b>72.</b> Comportement de /dev/full ?</summary>

> Simule un disque plein

</details>

<details><summary><b>73.</b> Différence /dev/random et /dev/urandom ?</summary>

> random : entropie matérielle · urandom : pseudo-aléatoire, plus rapide

</details>


### Liens

<details><summary><b>74.</b> Que contient un lien symbolique ?</summary>

> Un chemin (pointeur vers un chemin, comme un raccourci)

</details>

<details><summary><b>75.</b> Que devient un lien symbolique si sa cible est supprimée ?</summary>

> Un lien cassé (broken link)

</details>

<details><summary><b>76.</b> Vers quoi pointe un lien physique ?</summary>

> Le même inode (nouvelle entrée de répertoire)

</details>

<details><summary><b>77.</b> Quand un fichier avec des liens physiques est-il vraiment supprimé ?</summary>

> Quand son nombre de liens tombe à 0

</details>


### Examen

<details><summary><b>78.</b> cp source dest : quel inode a dest ?</summary>

> Un nouvel inode (copie)

</details>

<details><summary><b>79.</b> Deux commandes pour créer un lien physique ?</summary>

> cp -l ou ln

</details>

<details><summary><b>80.</b> Commande pour créer un lien symbolique ?</summary>

> ln -s

</details>


### Liens

<details><summary><b>81.</b> Commande pour afficher la cible d'un lien symbolique ?</summary>

> readlink lien

</details>

<details><summary><b>82.</b> Comment file détermine le type d'un fichier ?</summary>

> Par magic number

</details>


### Types de fichiers Unix

<details><summary><b>83.</b> <i>Complète :</i> Sous Unix, presque tout est <code>_____</code>.</summary>

> Sous Unix, presque tout est **fichier**.

</details>


### Examen

<details><summary><b>84.</b> <i>Complète :</i> ln -s crée un nouveau fichier de type <code>_____</code> ; ln crée une entrée vers le <code>_____</code>.</summary>

> ln -s crée un nouveau fichier de type **l** ; ln crée une entrée vers le **même inode**.

</details>


---

## Ce que le cours ne dit pas

- **La section 6 du manuel** n'apparaît pas dans le tableau des sections (il passe de 5 à 7).
- **`/tmp` et `/usr`** : le cours les liste sans rien en dire de plus que « temporaires » et « UNIX System Resources ». Je n'ai donc pas fait de carte sur ce qu'ils contiennent.
- **« Inode »** est utilisé ici mais défini seulement au §6 : cartes à venir avec les §5-7.
- Ce `.md` est un **résumé généré** à partir des documents du cours 2025-2026 (dernière ligne du fichier). Pour le détail, vois les PDF : `08-10-2025/CM/slides.arborescence.pdf`, `25-09-2025/CM/demo.man.pdf`, `25-09-2025/CM/slides.introduction_sysadmin.pdf`.


---

## Importer dans Anki

Les cartes sont aussi dans deux fichiers prêts à importer, à côté de celui-ci :

- [`Cartes_S1-4_anki.txt`](Cartes_S1-4_anki.txt) : les cartes question/réponse, à importer en type **Basique** ;
- [`Cartes_S1-4_anki_trous.txt`](Cartes_S1-4_anki_trous.txt) : les cartes à trous, à importer en type **Texte à trous**.

Dans Anki : **Fichier → Importer**, choisis le fichier, puis vérifie que le séparateur est **Tabulation** et le type de note.
