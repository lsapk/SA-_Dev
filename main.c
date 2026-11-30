#include <stdio.h>
#include <stdlib.h>
#include "type.h"
#include "en_voiture.h"

#define Test "trains_1000_voies_10.csv"


int main()
{
    FILE* f = fopen(Test, "r");
    if(f == NULL){
        perror("Echec de l'ouverturre du fichier");
        exit(EXIT_FAILURE);
    }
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
    fclose(f);
    return 0;
}
