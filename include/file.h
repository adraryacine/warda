#ifndef FILE_H
#define FILE_H

#include "structures.h"

/* Initialiser la file d'attente */
void initialiserFile(FileAttente *file);

/* Verifier si la file est vide */
int fileEstVide(const FileAttente *file);

/* Ajouter un patient a la fin de la file */
int enfilerPatient(FileAttente *file, Patient patient);

/* Retirer le patient en tete de file */
int defilerPatient(FileAttente *file, Patient *patient);

/* Afficher le contenu de la file */
void afficherFile(const FileAttente *file);

#endif
