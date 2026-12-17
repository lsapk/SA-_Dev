#include <stdio.h>
#include <stdlib.h>
#include <string.h> /* Q3 - strcmp compare les noms. */
#include "en_voiture.h"

int extraire_chaine(FILE *f, char champ[], char separateur)
{
    int i = 0;
    int carac = fgetc(f);


    while (carac != EOF && carac != separateur && carac != ',' && carac != '\n') {
        if (i < TAILLE_CHAMP - 1) {
            champ[i] = carac;
            i++;
        }
        carac = fgetc(f);
    }

    champ[i] = '\0';
    return carac;
}

int importer_train(FILE *f, Train tab[], int capacite)
{
    int i = 0;
    char champ[TAILLE_CHAMP];

    while (i < capacite) {
        int fin = extraire_chaine(f, champ, ',');
        if (fin == EOF) {
            break;
        }

        if (fin == ',') {
            tab[i].numTrain = atoi(champ);
            extraire_chaine(f, tab[i].type, ',');
            extraire_chaine(f, tab[i].destination, ',');
            extraire_chaine(f, champ, ',');
            tab[i].voie = atoi(champ);
            extraire_chaine(f, champ, ',');
            tab[i].heure_depart = atoi(champ);
            fin = extraire_chaine(f, champ, ',');
            tab[i].retard = atoi(champ);

            /* Q3 - Lire les voyageurs avant de passer au train suivant. */
            tab[i].nbVoyageurs = importer_voyageur(f, tab[i].tab, MAX_VOYAGEURS, fin);
            i++;
        }
    }

    return i;
}

/* Q3 - Lit les voyageurs du train dont on vient de lire le retard. */
int importer_voyageur(FILE *f, Voyageur vtab[], int capacite, int fin)
{
    int j = 0;
    char champ[TAILLE_CHAMP];

    /* Une virgule annonce un voyageur. Les ':' separent ses champs. */
    while (fin == ',' && j < capacite) {
        fin = extraire_chaine(f, champ, ':');
        if (fin != ':') {
            break;
        }
        vtab[j].id = atoi(champ);

        fin = extraire_chaine(f, vtab[j].nom, ':');
        if (fin != ':') {
            break;
        }

        fin = extraire_chaine(f, champ, ':');
        if (fin != ':') {
            break;
        }
        vtab[j].voiture = atoi(champ);

        /* Le prix termine le voyageur. On garde -1 si le prix est vide. */
        fin = extraire_chaine(f, champ, ',');
        if (champ[0] == '\0') {
            vtab[j].prix = -1;
        } else {
            vtab[j].prix = atof(champ);
        }
        j++;
    }

    return j;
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

void trier_voyageurs(Voyageur vtab[], int nbVoyageurs)
{
    for (int i = 0; i < nbVoyageurs - 1; i++) {
        for (int j = 0; j < nbVoyageurs - 1 - i; j++) {
            if (vtab[j].voiture > vtab[j + 1].voiture ||
                (vtab[j].voiture == vtab[j + 1].voiture &&
                 strcmp(vtab[j].nom, vtab[j + 1].nom) > 0)) {
                Voyageur tmp = vtab[j];
                vtab[j] = vtab[j + 1];
                vtab[j + 1] = tmp;
            }
        }
    }
}

void affichage_infos_train(int num, Train tab[], int nbtrain)
{
    int i = 0;
    while (i < nbtrain && tab[i].numTrain != num) {
        i++;
    }


    if (i == nbtrain) {
        printf("Train %d introuvable.\n", num);
        return;
    }


    afficher_trains(&tab[i], 1);

    trier_voyageurs(tab[i].tab, tab[i].nbVoyageurs);
    printf("\nVoyageurs (%d)\n", tab[i].nbVoyageurs);
    printf("Id | Nom | Voiture |\n");


    for (int j = 0; j < tab[i].nbVoyageurs; j++) {
        printf("%d | ", tab[i].tab[j].id);
        if (tab[i].tab[j].nom[0] == '\0') {
            printf("Non renseigne");
        } else {
            printf("%s", tab[i].tab[j].nom);
        }
        printf(" | %d \n", tab[i].tab[j].voiture);

    }
}
//q5
void supr_voyageur(int numtrain, Train tab[], int nbtrain) {
    case (){

    }
}
