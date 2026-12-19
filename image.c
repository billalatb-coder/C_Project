#include "image.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

image lire_image(const char *nom_fichier)
{
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL)
    {
        perror("Erreur d'ouverture de fichier");
        exit(EXIT_FAILURE);
    }
    char format[3];
    fscanf(fichier, "%2s", format);
    if (strcmp(format, "P3") != 0)
    {
        printf("Erreur : format PPM invalide\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    image img;

    if (fscanf(fichier, "%d %d %d", &img.largeur, &img.hauteur, &img.maxval) != 3)
    {
        printf("En-tête PPM invalide\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }
    int nb_pixel = img.largeur * img.hauteur;

    img.pixels = malloc(nb_pixel * sizeof(pixel));

    if (img.pixels == NULL)
    {
        perror("Erreur d'allocation memoire");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < nb_pixel; i++)
    {

        if (fscanf(fichier, "%d %d %d",
                   &img.pixels[i].R,
                   &img.pixels[i].G,
                   &img.pixels[i].B) != 3)
        {
            printf("Erreur lecture des pixels\n");
            free(img.pixels);
            fclose(fichier);
            exit(EXIT_FAILURE);
        }
    }
    fclose(fichier);
    return img;
}