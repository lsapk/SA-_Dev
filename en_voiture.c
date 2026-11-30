#include "type.h"
#include "en_voiture.h"
#include <stdio.h>
#include <stdlib.h>


void affiche_train(FILE* f){

    char numTrain[10], voie[10], retard[10], heure_depart[10];
    char type[10], destination[10];
    while( !feof(f)){
        extraire_chaine(f, numTrain);
        extraire_chaine(f, type);
        extraire_chaine(f, destination);
        extraire_chaine(f, voie);
        extraire_chaine(f, heure_depart);
        extraire_chaine(f, retard);
        fprintf(f, "%s %s %s %s %s %s\n",numTrain, type, destination, voie, heure_depart, retard);
    }

}

void extraire_chaine(FILE* f, char* donnee){
    int i=0;
    int carac =fgetc(f);
    while(carac != EOF && carac != ',' && carac != '\n'){
        donnee[i]=carac;
        i++;
        carac=fgetc(f);
    }
    donnee[i]='\0';
    while(carac != EOF && (carac ==',' || carac == '\n'))
        carac = fgetc(f);
    ungetc(carac, f);
}


