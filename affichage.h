#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include "image.h"
#include "mosaique.h"
#include "UVSQ_GRAPHICS_2/uvsqgraphics_2.h"

typedef struct
{
    int ligne_depart;
    int colonne_depart;
    int nb_lignes;
    int nb_colonnes;
} zone_mosaique;

void afficher_image(image img, int x_depart, int y_depart);
int afficher_mosaique(int **mosaique, image_reference references[], int nb_lignes,
                      int nb_colonnes,
                      int nb_references);

zone_mosaique calculer_zone_centrale(zone_mosaique zone_actuelle);

int afficher_zone_mosaique(
    int **mosaique,
    image_reference references[],
    int nb_lignes_mosaique,
    int nb_colonnes_mosaique,
    int nb_references,
    zone_mosaique zone,
    int largeur_piece,
    int hauteur_piece);

void lancer_zoom_base(
    int **mosaique,
    image_reference references[],
    int nb_lignes,
    int nb_colonnes,
    int nb_references,
    int delai_ms);
#endif
