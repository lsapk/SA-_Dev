#include <stdio.h>
#include <stdlib.h>
#include "en_voiture.h"

#define FICHIER "trains_1000_voies_10.csv"

int main(void)
{
    Train tabTrain[MAX_TRAINS];
    int nbTrains, nbVoies, choix, numTrain, id, heure;
    char champ[TAILLE_CHAMP];
    FILE *f = fopen(FICHIER, "r");

    if (f == NULL) {
        printf("Impossible d'ouvrir %s.\n", FICHIER);
        return 1;
    }

    // La premiere ligne contient seulement le nombre de voies
    extraire_chaine(f, champ, ',');
    nbVoies = atoi(champ);
    nbTrains = importer_train(f, tabTrain, MAX_TRAINS);
    fclose(f);

    if (nbTrains == 0) {
        printf("Aucun train dans le fichier.\n");
        return 1;
    }
    printf("%d trains et %d voies\n", nbTrains, nbVoies);

    choix = -1;
    while (choix != 0) {
        printf("\n    En voiture ! \n");
        printf(" 1. Afficher tous les trains\n");
        printf(" 2. Rechercher par destination ou tranche horaire\n");
        printf(" 3. Afficher un train et ses voyageurs\n");
        printf(" 4. Afficher les departs des deux prochaines heures\n");
        printf(" 5. Ajouter ou supprimer un voyageur\n");
        printf(" 6. Afficher les voies non attribuees et les donnees manquantes\n");
        printf(" 7. Completer ou modifier un nom ou un prix\n");
        printf(" 8. Sauvegarder dans un fichier\n");
        printf(" 9. Filtrer par destination, type et horaire\n");
        printf("10. Attribuer les voies automatiquement\n");
        printf(" 0. Quitter\n");
        printf("Votre choix : ");
        if (scanf("%d", &choix) != 1) {
            printf("Saisie incorrecte.\n");
            return 1;
        }

        switch (choix) {
            case 1:
                afficher_trains(tabTrain, nbTrains);
                break;

            case 2:
                // rechercher_trains(tabTrain, nbTrains);
                printf("Recherche a faire.\n");
                break;

            case 3:
                printf("Numero du train : ");
                if (scanf("%d", &numTrain) != 1) {
                    printf("Saisie incorrecte.\n");
                    return 1;
                }
                affichage_infos_train(numTrain, tabTrain, nbTrains);
                break;

            case 4:
                printf("Heure de depart (HHMM) : ");
                if (scanf("%d", &heure) != 1) {
                    printf("Saisie incorrecte.\n");
                    return 1;
                }
                if (heure < 0 || heure > 2359 || heure % 100 > 59) {
                    printf("Heure incorrecte.\n");
                } else {
                    // afficher_departs(tabTrain, nbTrains, heure);
                    printf("Affichage des departs a faire.\n");
                }
                break;

            case 5:
                printf("Numero du train : ");
                if (scanf("%d", &numTrain) != 1) {
                    printf("Saisie incorrecte.\n");
                    return 1;
                }
                supr_ajouter_voyageur(numTrain, tabTrain, nbTrains);
                break;

            case 6:
                // afficher_manquants(tabTrain, nbTrains);
                printf("Affichage des donnees manquantes a faire.\n");
                break;

            case 7:
                printf("Numero du train : ");
                if (scanf("%d", &numTrain) != 1) {
                    printf("Saisie incorrecte.\n");
                    return 1;
                }
                printf("Id du voyageur : ");
                if (scanf("%d", &id) != 1) {
                    printf("Saisie incorrecte.\n");
                    return 1;
                }
                // modifier_voyageur(tabTrain, nbTrains, numTrain, id);
                printf("Modification a faire pour le voyageur %d du train %d.\n", id, numTrain);
                break;

            case 8:
                // sauvegarder(tabTrain, nbTrains, nbVoies);
                printf("Sauvegarde a faire. Aucun fichier modifie.\n");
                break;

            case 9:
                // filtrer_trains(tabTrain, nbTrains);
                printf("Filtres a faire.\n");
                break;

            case 10:
                // attribuer_voies(tabTrain, nbTrains, nbVoies);
                printf("Attribution des voies a faire.\n");
                break;

            case 11:
                // panneau_gare(tabTrain, nbTrains);
                printf("Panneau de gare a faire.\n");
                break;

            case 0:
                printf("Au revoir !\n");
                break;

            default:
                printf("Choix incorrect.\n");
        }
    }

    return 0;
}
