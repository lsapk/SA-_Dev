#include "type.h"
#include "en_voiture.h"
#include <stdio.h>
#include <stdlib.h>


void importer(FILE* f, Train tab[]){
    int i=0, j=0, carac;
    char donnee[50], passager[1000], donnee_passager[50];
    while( !feof(f)){
        extraire_chaine(f, donnee, ',');
        tab[i].numTrain = atoi(donnee);
        extraire_chaine(f, tab[i].type, ',');
        extraire_chaine(f, tab[i].destination, ',');
        extraire_chaine(f, donnee, ',');
        tab[i].voie = atoi(donnee);
        extraire_chaine(f, donnee, ',');
        tab[i].heure_depart = atoi(donnee);
        extraire_chaine(f, donnee, ',');
        tab[i].retard = atoi(donnee);
        carac = fgetc(f);
/*        while (carac =! '\n'){
            extraire_chaine(f, donnee_passager, ':');
            tab[i].tab[j].id = atoi(donnee);
            extraire_chaine(f, tab[i].tab[j].nom, ':');
            extraire_chaine(f, donnee_passager, ':');
            tab[i].tab[j].voiture = atoi(donnee);
            extraire_chaine(f, donnee_passager, ':');
            tab[i].tab[j].voiture = atoi(donnee);
            carac = fgetc(f);
        }*/
        i++;
        j=0;
    }
}


void extraire_chaine(FILE* f, char* donnee, char separateur){
    int i=0;
    int carac =fgetc(f);
    while(carac != EOF && carac != separateur && carac != '\n'){
        donnee[i]=carac;
        i++;
        carac=fgetc(f);
    }
    donnee[i]='\0';
    while(carac != EOF && (carac ==separateur || carac == '\n'))
        carac = fgetc(f);
    ungetc(carac, f);
}
