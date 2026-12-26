#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

            tab[i].nbVoyageurs = importer_voyageur(f, tab[i].tab, MAX_VOYAGEURS, fin);
            i++;
        }
    }

    return i;
}

int importer_voyageur(FILE *f, Voyageur vtab[], int capacite, int fin)
{
    int j = 0;
    char champ[TAILLE_CHAMP];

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
    printf("Numero - Type - Destination - Voie - Depart prevu - Etat\n");

    for (int i = 0; i < nbTrains; i++) {
        printf("%d - %s - %s - ", tab[i].numTrain, tab[i].type, tab[i].destination);

        if (tab[i].voie == 0) {
            printf("Non attribuee");
        } else {
            printf("%d", tab[i].voie);
        }

        int heures = tab[i].heure_depart / 100;
        int minutes = tab[i].heure_depart % 100;
        printf(" - ");
        if (heures < 10) {
            printf("0");
        }
        printf("%d:", heures);
        if (minutes < 10) {
            printf("0");
        }
        printf("%d - ", minutes);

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
    printf("Id - Nom - Voiture - Prix_billet\n");


    for (int j = 0; j < tab[i].nbVoyageurs; j++) {
        printf("%d - ", tab[i].tab[j].id);
        if (tab[i].tab[j].nom[0] == '\0') {
            printf("Non renseigne");
        }
        else {
            printf("%s", tab[i].tab[j].nom);
        }
        printf(" - %d - ", tab[i].tab[j].voiture);
        if (tab[i].tab[j].prix == -1) {
            printf("Non renseigne\n");
        } else {
            printf("%.2f euros\n", tab[i].tab[j].prix);
        }
    }
}

//q5
void supr_ajouter_voyageur(int numtrain, Train tab[], int nbtrain) {
    int action;
    int id, voiture;
    int i, j;
    char nom[TAILLE_CHAMP];
    double prix;

    // Le main demande deja le numero. On cherche le train pour les deux actions.
    i = 0;
    while (i < nbtrain && tab[i].numTrain != numtrain) {
        i++;
    }
    if (i == nbtrain) {
        printf("Train introuvable.\n");
        return;
    }

    printf("Taper 1 pour ajouter un voyageur\n");
    printf("Taper 2 pour supprimer un voyageur\n");
    scanf("%d", &action);
    if ( action != 1 && action != 2) {
        printf("Saisie incorrecte.\n");
        return;
    }

    if (action == 1) {
        if (tab[i].nbVoyageurs >= MAX_VOYAGEURS) {
            printf("Train complet.\n");
            return;
        }

        printf("Saisir un id, un nom, une voiture et un prix : ");
        scanf("%d %s %d %lf", &id, nom, &voiture, &prix);

        // Deux voyageurs du meme train doivent pouvoir etre distingues par leur id.
        for (j = 0; j < tab[i].nbVoyageurs; j++) {
            if (tab[i].tab[j].id == id) {
                printf("Cet id existe deja dans ce train.\n");
                return;
            }
        }

        // Avec 3 voyageurs aux indices 0, 1 et 2, la prochaine place est l'indice 3.
        j = tab[i].nbVoyageurs;
        tab[i].tab[j].id = id;
        strcpy(tab[i].tab[j].nom, nom);
        tab[i].tab[j].voiture = voiture;
        tab[i].tab[j].prix = prix;
        tab[i].nbVoyageurs++;
        printf("Voyageur ajoute.\n");
    }
    else if (action == 2) {
        printf("Saisir un id de voyageur : ");
        scanf("%d", &id)

        j = 0;
        while (j < tab[i].nbVoyageurs && tab[i].tab[j].id != id) {
            j++;
        }
        if (j == tab[i].nbVoyageurs) {
            printf("Voyageur introuvable.\n");
            return;
        }

        while (j < tab[i].nbVoyageurs - 1) {
            tab[i].tab[j] = tab[i].tab[j + 1];
            j++;
        }
        tab[i].nbVoyageurs--;
        printf("Voyageur supprime.\n");
    }
    else {
        printf("Choix incorrect.\n");
    }
}
