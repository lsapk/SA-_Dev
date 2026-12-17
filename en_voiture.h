#ifndef EN_VOITURE_H_INCLUDED
#define EN_VOITURE_H_INCLUDED

#include <stdio.h>
#include "type.h"

/* Q3 - Le separateur depend du champ qu'on lit. */
int extraire_chaine(FILE *f, char champ[], char separateur);
int importer_train(FILE *f, Train tab[], int capacite);
void afficher_trains(Train tab[], int nbTrains);
void affichage_infos_train(int num, Train tab[], int nbtrain);
int importer_voyageur(FILE *f, Voyageur tab[], int capacite, int fin);


#endif
