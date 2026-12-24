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

/************************************************************ */
image reduire_image(image img)
{
    image img_redui;

    int h = img_redui.hauteur = img.hauteur / 2;
    int l = img_redui.largeur = img.largeur / 2;
    img_redui.maxval = img.maxval;

    img_redui.pixels = malloc(h * l * sizeof(pixel));

    if (img_redui.pixels == NULL)
    {
        perror("Erreur allocation!\n");
        exit(EXIT_FAILURE);
    }

    pixel p1, p2, p3, p4;

    for (int i = 0; i < h; i++)
    {
        for (int j = 0; j < l; j++)
        {
            p1 = img.pixels[2 * i * 2 * l + 2 * j];
            p2 = img.pixels[(2 * i + 1) * l * 2 + 2 * j];
            p3 = img.pixels[2 * i * l * 2 + (2 * j + 1)];
            p4 = img.pixels[(2 * i + 1) * 2 * l + (2 * j + 1)];

            img_redui.pixels[i * l + j].R = (p1.R + p2.R + p3.R + p4.R) / 4;
            img_redui.pixels[i * l + j].G = (p1.G + p2.G + p3.G + p4.G) / 4;
            img_redui.pixels[i * l + j].B = (p1.B + p2.B + p3.B + p4.B) / 4;
        }
    }

    return img_redui;
}

/*************************************************************************************** */

pixel coleur_moyenne(image img)
{
    int r_moy, g_moy, b_moy;
    r_moy = g_moy = b_moy = 0;
    int taille = img.hauteur * img.largeur;
    pixel p;

    for (int i = 0; i < taille; i++)
    {
        r_moy = r_moy + img.pixels[i].R;
        g_moy = g_moy + img.pixels[i].G;
        b_moy = b_moy + img.pixels[i].B;
    }
    r_moy = r_moy / taille;
    g_moy = g_moy / taille;
    b_moy = b_moy / taille;

    p.R = r_moy;
    p.G = g_moy;
    p.B = b_moy;

    return p;
}

/******************************************************************************** */

void enregistrer_coleurs_moyennes(const char *nom, image img, FILE *fichier)
{
    if (fichier == NULL)
    {
        return;
    }

    pixel p;
    p = coleur_moyenne(img);

    fprintf(fichier, "%s %d %d %d\n", nom, p.R, p.G, p.B);
}