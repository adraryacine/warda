#ifndef FICHIERS_H
#define FICHIERS_H

#include "structures.h"

/* Sauvegarder les patients dans un fichier texte */
int sauvegarderPatientsTexte(const char *nomFichier, const FileAttente *file, const ListeObservation *obs);

/* Charger les patients depuis un fichier texte */
int chargerPatientsTexte(const char *nomFichier, FileAttente *file, ListeObservation *obs);

#endif
