#ifndef IMAGE_H
#define IMAGE_H
#include <stdio.h>
typedef struct
{
    int R;
    int G;
    int B;
} pixel;

typedef struct
{
    int largeur;
    int hauteur;
    int maxval;
    pixel *pixels; // tableau de pixels de frome R0 G0 B0 R1 G1 B1 R2 G2 B2 ...
} image;
/*****************************Fonctions************************* */
image lire_image(const char *nom_fichier);           // Charger une image dans la memoire
image recadrer_4_3(image img);                       // recadrer l'image au format 4:3 et retourner la nouvelle image recadre
image redimensionner_image(image img);               // transformer l’image en format 1024 × 768
void ecrire_ppm(image img, const char *nom_fichier); // Ecrire l'image charge dans la memoire dans un fichier
image reduire_image(image img);                      // reduire les dimension d l'image par 2
pixel coleur_moyenne(image img);                     // calculer la coleur moyenne d'une image
void enregistrer_coleurs_moyennes(const char *nom, image img, FILE *fichier);
#endif