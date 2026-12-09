#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

typedef struct{
    int id, voiture;
    char nom[50];
    double prix;
} Voyageur;

 typedef struct {
    int numTrain, voie, retard, heure_depart;
    char type[50], destination[50];
    Voyageur tab[85];
}  Train;

#endif // TYPE_H_INCLUDED
