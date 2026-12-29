#ifndef MOSAIQUE_H
#define MOSAIQUE_H
#include "image.h"
#include <stdio.h>

typedef struct
{
    char nom[256];
    pixel coleur_moyenne;
} image_reference;

image_reference *charger_references(const char *nom_fichier, int *nb_references);
pixel couleur_bloc(image img, int x, int y);

#endif