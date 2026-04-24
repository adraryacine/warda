#ifndef STATS_H
#define STATS_H

#include "structures.h"

/* Afficher des statistiques simples du service des urgences */
void afficherStatistiques(const FileAttente *file, const ListeObservation *obs, int nbSortis, int nbTransferes);

#endif
