#ifndef CONSTANTES_H
#define CONSTANTES_H

/*
 * constantes.h
 * Ce fichier contient les constantes globales utilisées dans tout le projet.
 */

/* Taille maximale des chaines de caracteres */
#define TAILLE_NOM 50
#define TAILLE_PRENOM 50
#define TAILLE_CIN 20
#define TAILLE_SYMPTOMES 200
#define TAILLE_DIAGNOSTIC 200
#define TAILLE_TRAITEMENT 200
#define TAILLE_FICHIER 100

/* Priorites (plus le nombre est petit, plus le patient est urgent) */
#define PRIORITE_1 1
#define PRIORITE_2 2
#define PRIORITE_3 3

/* Capacite logique (utile pour des tableaux statiques si besoin) */
#define MAX_PATIENTS 1000

#endif
