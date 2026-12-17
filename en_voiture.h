#ifndef EN_VOITURE_H_INCLUDED
#define EN_VOITURE_H_INCLUDED

#include <stdio.h>
#include "type.h"

int extraire_chaine(FILE *f, char champ[]);
int importer(FILE *f, Train tab[], int capacite);
void afficher_trains(Train tab[], int nbTrains);

#endif
