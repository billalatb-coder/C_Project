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

/******************************************************* */

image recadrer_4_3(image img)
{
    image img_rec;

    int l = img.largeur;
    int h = img.hauteur;
    int l_rec = l;
    int h_rec = h;
    int gauche = 0, haut = 0;

    if (3 * l > 4 * h) // trop large
    {
        l_rec = (4 * h) / 3; // nouvelle largeur
        gauche = (l - l_rec) / 2;
    }
    else
    {
        h_rec = (3 * l) / 4; // nouvelle hauteur
        haut = (h - h_rec) / 2;
    }

    img_rec.largeur = l_rec;
    img_rec.hauteur = h_rec;
    img_rec.maxval = img.maxval;

    int indice_source;
    int indice_dest;

    img_rec.pixels = malloc(l_rec * h_rec * sizeof(pixel));
    if (img_rec.pixels == NULL)
    {
        perror("Erreur allocation mémoire");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < h_rec; i++)
    {
        for (int j = 0; j < l_rec; j++)
        {
            indice_source = (i + haut) * l + (gauche + j);
            indice_dest = i * l_rec + j;
            img_rec.pixels[indice_dest] = img.pixels[indice_source];
        }
    }

    return img_rec;
}

/******************************************************************** */

image redimensionner_image(image img)
{
    image img_redim;
    img_redim.hauteur = 768;
    img_redim.largeur = 1024;
    img_redim.maxval = img.maxval;

    img_redim.pixels = malloc(1024 * 768 * sizeof(pixel));

    if (img_redim.pixels == NULL)
    {
        perror("Erreur allocation memoire!\n");
        exit(EXIT_FAILURE);
    }

    int indice_source, i_source, j_source, indice_destination;

    for (int i = 0; i < 768; i++)
    {
        for (int j = 0; j < 1024; j++)
        {
            indice_destination = i * 1024 + j;

            i_source = (i * img.hauteur) / 768;
            j_source = (j * img.largeur) / 1024;
            indice_source = i_source * img.largeur + j_source;

            img_redim.pixels[indice_destination] = img.pixels[indice_source];
        }
    }

    return img_redim;
}
/*********************************************** */

void ecrire_ppm(image img, const char *nom_fichier)
{
    FILE *f = fopen(nom_fichier, "w");

    if (f == NULL)
    {
        perror("Erreur ouverture fichier");
        exit(EXIT_FAILURE);
    }

    fprintf(f, "P3\n");
    fprintf(f, "%d %d\n", img.largeur, img.hauteur);
    fprintf(f, "%d\n", img.maxval);

    for (int i = 0; i < img.hauteur; i++)
    {
        for (int j = 0; j < img.largeur; j++)
        {
            int indice = i * img.largeur + j;

            fprintf(f, "%d %d %d ",
                    img.pixels[indice].R,
                    img.pixels[indice].G,
                    img.pixels[indice].B);
        }
        fprintf(f, "\n");
    }

    fclose(f);
}