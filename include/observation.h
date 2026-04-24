#ifndef OBSERVATION_H
#define OBSERVATION_H

#include "structures.h"

/* Initialiser la liste d'observation */
void initialiserObservation(ListeObservation *liste);

/* Ajouter un patient en observation */
int ajouterObservation(ListeObservation *liste, Patient patient);

/* Liberer un patient de l'observation (par id) */
int libererObservation(ListeObservation *liste, int idPatient);

/* Afficher tous les patients sous observation */
void afficherObservation(const ListeObservation *liste);

#endif
