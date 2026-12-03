# TD5 bis : problèmes de synchronisation

> Miroir du **TD5** · résumé §5 · sur papier · 1 h 30 · [corrigé](corrige.md)
>
> 📖 À lire avant : [cours 5](../cours/cours05.md)

## Exercice 1 : le télésiège

Un siège part quand **4** skieurs sont assis. Chaque skieur est un thread : il arrive, attend que son siège soit complet, puis appelle `glisser()`. Le quatrième arrivé appelle `demarrer()` **une seule fois**, avant que les autres glissent. Le nombre total de skieurs est un multiple de 4.

1. Quelles variables partagées ? Quel mutex, quel sémaphore, quelles valeurs initiales ?
2. Écris `void *skieur(void *)`.
3. Que se passe-t-il si un skieur fait `sem_wait` **avant** de rendre le mutex ?
4. Un skieur du deuxième groupe peut-il consommer un jeton destiné au premier ? Est-ce grave ici ?
5. Que se passe-t-il s'il y a 10 skieurs ?

## Exercice 2 : l'imprimante

Plusieurs employés déposent des documents dans un bac circulaire de 3 cases. **Une** imprimante les prend dans l'ordre du bac. Un employé attend si le bac est plein, l'imprimante dort s'il est vide.

```c
#define CAP 3
int bac[CAP], tete = 0, queue = 0;
```

1. Quels sémaphores, avec quelles valeurs initiales ?
2. Écris `deposer(int doc)` et `int retirer(void)`.
3. Faut-il un mutex pour `queue` ? Pour `tete` ? Et avec deux imprimantes ?
4. Un étudiant écrit, dans `deposer`, `lock` **puis** `sem_wait(&libres)`, et utilise le même mutex dans `retirer`. Donne un scénario de blocage.
5. Comment arrêter proprement l'imprimante quand tous les employés ont fini ?

## Exercice 3 : le musée

Plusieurs visiteurs peuvent être dans la salle en même temps. L'agent d'entretien ne nettoie que dans une salle **vide**. La solution est celle des lecteurs et écrivains du cours (visiteur = lecteur, agent = écrivain). Une visite dure 3, un nettoyage 4, le reste est instantané.

1. Visiteurs aux dates 0, 2 et 4, agent à la date 1. Donne le début et la fin de chaque action.
2. Avec deux visiteurs qui reviennent sans cesse, construis une famine pour l'agent.
3. Ajoute un sémaphore pour qu'aucun nouveau visiteur n'entre quand l'agent attend. Refais la question 1.
4. Avec ta solution, un agent peut-il entrer alors qu'un visiteur est passé par le tourniquet, mais n'a pas encore incrémenté `nb_visiteurs` ? Est-ce un problème ?
5. La salle ne peut contenir que 20 visiteurs. Que faut-il ajouter, et **où** ?
