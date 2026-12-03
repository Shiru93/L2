#ifndef CALC_H
#define CALC_H
#include <stdint.h>

#define PORT_CALC 5454
#define TAILLE_REQ 9   /* op(1) a(4) b(4) */
#define TAILLE_REP 5   /* statut(1) resultat(4) */

/* statuts */
#define OK 0
#define ERR_OP 1       /* opérateur inconnu */
#define ERR_DIV 2      /* division par zéro */
#define ERR_MSG 3      /* message de mauvaise taille */
#endif
