#ifndef STRUCTURES_H
#define STRUCTURES_H

#include "constantes.h"

/*
 * structures.h
 * Definitions des structures de donnees communes a tous les modules.
 */

/* Etat d'un patient dans l'hopital */
typedef enum {
    EN_ATTENTE = 0,
    EN_CONSULTATION = 1,
    SOUS_OBSERVATION = 2,
    SORTI = 3,
    TRANSFERE = 4
} EtatPatient;

/* Structure principale d'un patient */
typedef struct {
    int id;
    char nom[TAILLE_NOM];
    char prenom[TAILLE_PRENOM];
    int age;
    char cin[TAILLE_CIN];
    int priorite;
    char symptomes[TAILLE_SYMPTOMES];
    EtatPatient etat;
} Patient;

/* Noeud utilise pour la file d'attente (liste chainee) */
typedef struct Noeud {
    Patient patient;
    struct Noeud *suivant;
} Noeud;

/* File d'attente (pointeur tete + queue) */
typedef struct {
    Noeud *tete;
    Noeud *queue;
    int taille;
} FileAttente;

/* Resultat d'une consultation */
typedef struct {
    int idPatient;
    char diagnostic[TAILLE_DIAGNOSTIC];
    char traitement[TAILLE_TRAITEMENT];
    int orienterObservation;      /* 1 = oui, 0 = non */
    int transfererDepartement;    /* 1 = oui, 0 = non */
} Consultation;

/* Noeud pour la liste des patients sous observation */
typedef struct NoeudObservation {
    Patient patient;
    struct NoeudObservation *suivant;
} NoeudObservation;

/* Liste chainee des patients sous observation */
typedef struct {
    NoeudObservation *tete;
    int taille;
} ListeObservation;

#endif
