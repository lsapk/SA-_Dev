#ifndef EN_VOITURE_H_INCLUDED
#define EN_VOITURE_H_INCLUDED

#include <stdio.h>
#include "type.h"
#define MAX_TRAINS 1000

//rajouter specification et auteur
void trier_voyageurs(Voyageur vtab[], int nbVoyageurs);
int extraire_chaine(FILE *f, char champ[], char separateur);
int importer_train(FILE *f, Train tab[], int capacite);
void afficher_trains(Train tab[], int nbTrains);
void affichage_infos_train(int num, Train tab[], int nbtrain);
int importer_voyageur(FILE *f, Voyageur tab[], int capacite, int fin);
void supr_ajouter_voyageur(int numtrain, Train tab[], int nbtrain) ;


#endif
