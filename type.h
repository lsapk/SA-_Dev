#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

#define TAILLE_CHAMP 50

typedef struct{
    int id, voiture;
    char nom[50];
    double prix;
} Voyageur;

 typedef struct {
    int numTrain, voie, retard, heure_depart;
    char type[TAILLE_CHAMP], destination[TAILLE_CHAMP];
    Voyageur tab[85];
}  Train;

#endif // TYPE_H_INCLUDED
