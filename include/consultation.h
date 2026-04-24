#ifndef CONSULTATION_H
#define CONSULTATION_H

#include "structures.h"

/* Enregistrer le resultat de la consultation d'un patient */
void enregistrerConsultation(const Patient *patient, Consultation *consultation);

/* Afficher un resultat de consultation */
void afficherConsultation(const Consultation *consultation);

#endif
