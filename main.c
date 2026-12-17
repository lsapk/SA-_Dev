#include <stdio.h>
#include <stdlib.h>
#include "type.h"
#include "en_voiture.h"

#define TEST "trains_1000_voies_10.csv"
#define MAX_TRAINS 1000

Train tab[MAX_TRAINS];

int main(void)
{
    FILE *f = fopen(TEST, "r");
    if (f == NULL) {
        printf("Impossible d'ouvrir %s.\n", TEST);
        return EXIT_FAILURE;
    }
    int nbTrains = importer_train(f, tab, MAX_TRAINS);
    fclose(f);

    if (nbTrains == 0) {
        printf("Aucun train lu dans %s.\n", TEST);
        return EXIT_FAILURE;
    }

    /* Q3 - Chaque train contient deja ses voyageurs. */
    int numtrain;
    printf("Numtrain : ");
    if (scanf("%d", &numtrain) != 1) {
        printf("Entrez un numero valide.\n");
        return EXIT_FAILURE;
    }
    affichage_infos_train(numtrain, tab, nbTrains);
    return EXIT_SUCCESS;
}
