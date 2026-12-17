#include <stdio.h>
#include <stdlib.h>
#include "en_voiture.h"

int extraire_chaine(FILE *f, char champ[])
{
    int i = 0;
    int carac = fgetc(f);

    while (carac != EOF && carac != ',' && carac != '\n') {
        if (i < TAILLE_CHAMP - 1) {
            champ[i] = carac;
            i++;
        }
        carac = fgetc(f);
    }

    champ[i] = '\0';
    return carac;
}

int importer(FILE *f, Train tab[], int capacite)
{
    int i = 0;
    char champ[TAILLE_CHAMP];

    while (i < capacite) {
        int fin = extraire_chaine(f, champ);
        if (fin == EOF) {
            break;
        }

        if (fin == ',') {
            tab[i].numTrain = atoi(champ);
            extraire_chaine(f, tab[i].type);
            extraire_chaine(f, tab[i].destination);
            extraire_chaine(f, champ);
            tab[i].voie = atoi(champ);
            extraire_chaine(f, champ);
            tab[i].heure_depart = atoi(champ);
            fin = extraire_chaine(f, champ);
            tab[i].retard = atoi(champ);

            while (fin != '\n' && fin != EOF) {
                fin = fgetc(f);
            }
            i++;
        }
    }

    return i;
}

void afficher_trains(Train tab[], int nbTrains)
{
    printf("Numero | Type | Destination | Voie | Depart prevu | Etat\n");

    for (int i = 0; i < nbTrains; i++) {
        printf("%d | %s | %s | ", tab[i].numTrain, tab[i].type, tab[i].destination);

        if (tab[i].voie == 0) {
            printf("Non attribuee");
        } else {
            printf("%d", tab[i].voie);
        }

        int heures = tab[i].heure_depart / 100;
        int minutes = tab[i].heure_depart % 100;
        printf(" | %02d:%02d | ", heures, minutes);

        if (tab[i].retard == -1) {
            printf("Supprime\n");
        } else if (tab[i].retard == 0) {
            printf("A l'heure\n");
        } else {
            printf("Retarde de %d min\n", tab[i].retard);
        }
    }
}
