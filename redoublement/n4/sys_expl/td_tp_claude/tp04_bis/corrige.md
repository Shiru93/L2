# TP4 bis : corrigé

1. [banque.c](corrige/banque.c). `++` et `--` ne sont pas atomiques. Avec un sémaphore par compte, le total final **est juste**, mais le troisième thread peut voir 1999 ou 2001 entre les deux opérations d'un virement. Avec les deux verrous pris dans des ordres opposés : **interblocage**. Remède : toujours le même ordre.
2. [dialogue.c](corrige/dialogue.c). Valeurs initiales **(1, 0)**. Avec (1, 1), une réponse peut sortir avant sa question. Avec (2, 0), deux questions peuvent se suivre.
3. [chantier.c](corrige/chantier.c), **8,0 s** mesurées. Séquentiel 11, minimum plan → murs → électricité → peinture → visite = 1 + 3 + 2 + 1 + 1 = 8. **Un seul** thread en plus suffit : deux tâches au maximum se font en même temps (jardin pendant les murs, électricité pendant le toit).
