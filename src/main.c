#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/constantes.h"
#include "../include/structures.h"
#include "../include/file.h"
#include "../include/consultation.h"
#include "../include/observation.h"
#include "../include/fichiers.h"
#include "../include/stats.h"

/*
 * main.c
 *
 * Ce fichier contient:
 * 1) Un menu principal complet (8 options) demande par le mini-projet.
 * 2) Des implementations simples locales pour permettre de tester l'integration.
 *
 * IMPORTANT:
 * - Ces fonctions sont volontairement simples (niveau 1ere annee).
 * - Plus tard, chaque membre peut remplacer les fonctions de son module.
 */

/* ---------- Fonctions utilitaires simples ---------- */
static void viderBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* vide le buffer clavier */
    }
}

static int lireEntier(const char *message) {
    int x;
    printf("%s", message);
    while (scanf("%d", &x) != 1) {
        printf("Entrer un nombre valide: ");
        viderBuffer();
    }
    viderBuffer();
    return x;
}

static void lireChaine(const char *message, char *dest, int taille) {
    printf("%s", message);
    if (fgets(dest, taille, stdin) != NULL) {
        size_t n = strlen(dest);
        if (n > 0 && dest[n - 1] == '\n') {
            dest[n - 1] = '\0';
        }
    }
}

/* ---------- Implementations locales de la file ---------- */
void initialiserFile(FileAttente *file) {
    file->tete = NULL;
    file->queue = NULL;
    file->taille = 0;
}

int fileEstVide(const FileAttente *file) {
    return file->tete == NULL;
}

int enfilerPatient(FileAttente *file, Patient patient) {
    Noeud *nv = (Noeud *)malloc(sizeof(Noeud));
    if (nv == NULL) {
        return 0;
    }

    nv->patient = patient;
    nv->suivant = NULL;

    if (fileEstVide(file)) {
        file->tete = nv;
        file->queue = nv;
    } else {
        file->queue->suivant = nv;
        file->queue = nv;
    }

    file->taille++;
    return 1;
}

int defilerPatient(FileAttente *file, Patient *patient) {
    Noeud *tmp;

    if (fileEstVide(file)) {
        return 0;
    }

    tmp = file->tete;
    *patient = tmp->patient;
    file->tete = tmp->suivant;

    if (file->tete == NULL) {
        file->queue = NULL;
    }

    free(tmp);
    file->taille--;
    return 1;
}

void afficherFile(const FileAttente *file) {
    Noeud *p = file->tete;

    if (fileEstVide(file)) {
        printf("\n[INFO] La file d'attente est vide.\n");
        return;
    }

    printf("\n--- File d'attente (%d patient(s)) ---\n", file->taille);
    while (p != NULL) {
        printf("ID:%d | %s %s | Age:%d | Priorite:%d | Etat:%d\n",
               p->patient.id,
               p->patient.nom,
               p->patient.prenom,
               p->patient.age,
               p->patient.priorite,
               p->patient.etat);
        p = p->suivant;
    }
}

/* ---------- Implementations locales de l'observation ---------- */
void initialiserObservation(ListeObservation *liste) {
    liste->tete = NULL;
    liste->taille = 0;
}

int ajouterObservation(ListeObservation *liste, Patient patient) {
    NoeudObservation *nv = (NoeudObservation *)malloc(sizeof(NoeudObservation));
    if (nv == NULL) {
        return 0;
    }

    patient.etat = SOUS_OBSERVATION;
    nv->patient = patient;
    nv->suivant = liste->tete;
    liste->tete = nv;
    liste->taille++;

    return 1;
}

int libererObservation(ListeObservation *liste, int idPatient) {
    NoeudObservation *p = liste->tete;
    NoeudObservation *prec = NULL;

    while (p != NULL) {
        if (p->patient.id == idPatient) {
            if (prec == NULL) {
                liste->tete = p->suivant;
            } else {
                prec->suivant = p->suivant;
            }
            free(p);
            liste->taille--;
            return 1;
        }
        prec = p;
        p = p->suivant;
    }

    return 0;
}

void afficherObservation(const ListeObservation *liste) {
    NoeudObservation *p = liste->tete;

    if (liste->tete == NULL) {
        printf("\n[INFO] Aucun patient en observation.\n");
        return;
    }

    printf("\n--- Patients sous observation (%d) ---\n", liste->taille);
    while (p != NULL) {
        printf("ID:%d | %s %s | Age:%d\n",
               p->patient.id,
               p->patient.nom,
               p->patient.prenom,
               p->patient.age);
        p = p->suivant;
    }
}

/* ---------- Consultation (simple simulation) ---------- */
void enregistrerConsultation(const Patient *patient, Consultation *consultation) {
    consultation->idPatient = patient->id;

    lireChaine("Diagnostic: ", consultation->diagnostic, TAILLE_DIAGNOSTIC);
    lireChaine("Traitement: ", consultation->traitement, TAILLE_TRAITEMENT);
    consultation->orienterObservation = lireEntier("Mettre en observation ? (1=oui, 0=non): ");
    consultation->transfererDepartement = lireEntier("Transferer a un autre departement ? (1=oui, 0=non): ");
}

void afficherConsultation(const Consultation *consultation) {
    printf("\nConsultation du patient ID %d\n", consultation->idPatient);
    printf("Diagnostic : %s\n", consultation->diagnostic);
    printf("Traitement : %s\n", consultation->traitement);
    printf("Observation : %s\n", consultation->orienterObservation ? "Oui" : "Non");
    printf("Transfert   : %s\n", consultation->transfererDepartement ? "Oui" : "Non");
}

/* ---------- Sauvegarde / chargement basiques (texte) ---------- */
int sauvegarderPatientsTexte(const char *nomFichier, const FileAttente *file, const ListeObservation *obs) {
    FILE *f = fopen(nomFichier, "w");
    Noeud *p;
    NoeudObservation *q;

    if (f == NULL) {
        return 0;
    }

    fprintf(f, "FILE %d\n", file->taille);
    p = file->tete;
    while (p != NULL) {
        fprintf(f, "%d;%s;%s;%d;%s;%d;%s;%d\n",
                p->patient.id, p->patient.nom, p->patient.prenom,
                p->patient.age, p->patient.cin, p->patient.priorite,
                p->patient.symptomes, p->patient.etat);
        p = p->suivant;
    }

    fprintf(f, "OBS %d\n", obs->taille);
    q = obs->tete;
    while (q != NULL) {
        fprintf(f, "%d;%s;%s;%d;%s;%d;%s;%d\n",
                q->patient.id, q->patient.nom, q->patient.prenom,
                q->patient.age, q->patient.cin, q->patient.priorite,
                q->patient.symptomes, q->patient.etat);
        q = q->suivant;
    }

    fclose(f);
    return 1;
}

int chargerPatientsTexte(const char *nomFichier, FileAttente *file, ListeObservation *obs) {
    FILE *f = fopen(nomFichier, "r");
    int i, nFile, nObs;
    char ligne[800];

    if (f == NULL) {
        return 0;
    }

    /* Reset simple des structures (pour une version etudiante) */
    initialiserFile(file);
    initialiserObservation(obs);

    if (fscanf(f, "FILE %d\n", &nFile) != 1) {
        fclose(f);
        return 0;
    }

    for (i = 0; i < nFile; i++) {
        Patient p;
        if (fgets(ligne, sizeof(ligne), f) == NULL) {
            break;
        }
        if (sscanf(ligne, "%d;%49[^;];%49[^;];%d;%19[^;];%d;%199[^;];%d",
                   &p.id, p.nom, p.prenom, &p.age, p.cin,
                   &p.priorite, p.symptomes, (int *)&p.etat) == 8) {
            enfilerPatient(file, p);
        }
    }

    if (fscanf(f, "OBS %d\n", &nObs) != 1) {
        fclose(f);
        return 1;
    }

    for (i = 0; i < nObs; i++) {
        Patient p;
        if (fgets(ligne, sizeof(ligne), f) == NULL) {
            break;
        }
        if (sscanf(ligne, "%d;%49[^;];%49[^;];%d;%19[^;];%d;%199[^;];%d",
                   &p.id, p.nom, p.prenom, &p.age, p.cin,
                   &p.priorite, p.symptomes, (int *)&p.etat) == 8) {
            ajouterObservation(obs, p);
        }
    }

    fclose(f);
    return 1;
}

/* ---------- Statistiques simples ---------- */
void afficherStatistiques(const FileAttente *file, const ListeObservation *obs, int nbSortis, int nbTransferes) {
    printf("\n===== Statistiques =====\n");
    printf("Patients en attente      : %d\n", file->taille);
    printf("Patients en observation  : %d\n", obs->taille);
    printf("Patients sortis          : %d\n", nbSortis);
    printf("Patients transferes      : %d\n", nbTransferes);
}

/* ---------- Saisie patient ---------- */
static Patient saisirPatient(int id) {
    Patient p;
    p.id = id;

    lireChaine("Nom: ", p.nom, TAILLE_NOM);
    lireChaine("Prenom: ", p.prenom, TAILLE_PRENOM);
    p.age = lireEntier("Age: ");
    lireChaine("CIN: ", p.cin, TAILLE_CIN);
    p.priorite = lireEntier("Priorite (1 tres urgent, 2 moyen, 3 faible): ");
    lireChaine("Symptomes: ", p.symptomes, TAILLE_SYMPTOMES);
    p.etat = EN_ATTENTE;

    return p;
}

/* ---------- Menu principal ---------- */
int main(void) {
    FileAttente file;
    ListeObservation observation;

    int choix = -1;
    int prochainId = 1;
    int nbSortis = 0;
    int nbTransferes = 0;

    initialiserFile(&file);
    initialiserObservation(&observation);

    while (choix != 8) {
        printf("\n============================================\n");
        printf("      GESTION DES URGENCES HOSPITALIERES\n");
        printf("============================================\n");
        printf("1. Enregistrer un patient (file d'attente)\n");
        printf("2. Appeler le prochain patient + consultation\n");
        printf("3. Afficher la file d'attente\n");
        printf("4. Gerer les patients sous observation\n");
        printf("5. Sauvegarder les donnees (fichier texte)\n");
        printf("6. Charger les donnees (fichier texte)\n");
        printf("7. Afficher les statistiques\n");
        printf("8. Quitter\n");

        choix = lireEntier("Choix: ");

        switch (choix) {
            case 1: {
                Patient p = saisirPatient(prochainId++);
                if (enfilerPatient(&file, p)) {
                    printf("\n[OK] Patient ajoute avec succes.\n");
                } else {
                    printf("\n[ERREUR] Memoire insuffisante.\n");
                }
                break;
            }

            case 2: {
                Patient p;
                Consultation c;

                if (!defilerPatient(&file, &p)) {
                    printf("\n[INFO] Aucun patient en attente.\n");
                    break;
                }

                p.etat = EN_CONSULTATION;
                printf("\nPatient appele: %s %s (ID:%d)\n", p.nom, p.prenom, p.id);

                enregistrerConsultation(&p, &c);
                afficherConsultation(&c);

                if (c.transfererDepartement == 1) {
                    p.etat = TRANSFERE;
                    nbTransferes++;
                    printf("[INFO] Patient transfere vers un autre departement.\n");
                } else if (c.orienterObservation == 1) {
                    if (ajouterObservation(&observation, p)) {
                        printf("[INFO] Patient place en observation.\n");
                    } else {
                        printf("[ERREUR] Impossible d'ajouter en observation.\n");
                    }
                } else {
                    p.etat = SORTI;
                    nbSortis++;
                    printf("[INFO] Patient sorti avec ordonnance/consignes.\n");
                }
                break;
            }

            case 3:
                afficherFile(&file);
                break;

            case 4: {
                int sousChoix;
                printf("\n--- Observation ---\n");
                printf("1. Afficher les patients sous observation\n");
                printf("2. Liberer un patient (par ID)\n");
                sousChoix = lireEntier("Choix: ");

                if (sousChoix == 1) {
                    afficherObservation(&observation);
                } else if (sousChoix == 2) {
                    int id = lireEntier("ID patient a liberer: ");
                    if (libererObservation(&observation, id)) {
                        nbSortis++;
                        printf("[OK] Patient libere de l'observation.\n");
                    } else {
                        printf("[INFO] ID introuvable.\n");
                    }
                } else {
                    printf("[INFO] Sous-choix invalide.\n");
                }
                break;
            }

            case 5: {
                char nomFichier[TAILLE_FICHIER];
                lireChaine("Nom du fichier (ex: sauvegarde.txt): ", nomFichier, TAILLE_FICHIER);
                if (sauvegarderPatientsTexte(nomFichier, &file, &observation)) {
                    printf("[OK] Sauvegarde terminee.\n");
                } else {
                    printf("[ERREUR] Echec de sauvegarde.\n");
                }
                break;
            }

            case 6: {
                char nomFichier[TAILLE_FICHIER];
                lireChaine("Nom du fichier a charger: ", nomFichier, TAILLE_FICHIER);
                if (chargerPatientsTexte(nomFichier, &file, &observation)) {
                    printf("[OK] Chargement termine.\n");
                } else {
                    printf("[ERREUR] Echec de chargement.\n");
                }
                break;
            }

            case 7:
                afficherStatistiques(&file, &observation, nbSortis, nbTransferes);
                break;

            case 8:
                printf("\nFermeture du programme. Bon courage pour l'integration !\n");
                break;

            default:
                printf("\n[INFO] Choix invalide. Reessayer.\n");
                break;
        }
    }

    return 0;
}
