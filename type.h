#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

#define TAILLE_CHAMP 50
#define MAX_VOYAGEURS 85

typedef struct{
    int id, voiture;
    char nom[TAILLE_CHAMP];
    double prix;
} Voyageur;

 typedef struct {
    int numTrain, voie, retard, heure_depart;
    char type[TAILLE_CHAMP], destination[TAILLE_CHAMP];
    /* Q3 - Nombre de places effectivement remplies dans ce train. */
    Voyageur tab[MAX_VOYAGEURS];
    int nbVoyageurs;
}  Train;

#endif // TYPE_H_INCLUDED
