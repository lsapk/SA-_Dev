#include <stdio.h>
#include <stdlib.h>
#include "type.h"
#include "en_voiture.h"

#define TEST "trains_1000_voies_10.csv"


int main()
{
    Train tab[1000];
    FILE* f = fopen(TEST, "r");
    if(f == NULL){
        perror("Echec de l'ouverturre du fichier");
        exit(EXIT_FAILURE);
    }

    importer(f,tab);
    printf("%s", tab[1].destination);
    fclose(f);
    return 0;
}
