#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mosaique.h"

image_reference *charger_references(const char *nom_fichier, int *nb_references)
{
    if (nom_fichier == NULL || nb_references == NULL)
    {
        fprintf(stderr, "Arguments invalides\n");
        return NULL;
    }

    *nb_references = 0;

    FILE *f = fopen(nom_fichier, "r");

    if (f == NULL)
    {
        perror("Erreur ouverture fichier");
        return NULL;
    }

    char ligne[512];
    int compteur = 0;

    /* Premier parcours : compter les lignes non vides */
    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        if (ligne[0] != '\n' && ligne[0] != '\0')
        {
            compteur++;
        }
    }

    if (ferror(f))
    {
        perror("Erreur lecture fichier");
        fclose(f);
        return NULL;
    }

    if (compteur == 0)
    {
        fclose(f);
        return NULL;
    }

    image_reference *tab_ref = malloc(compteur * sizeof(image_reference));

    if (tab_ref == NULL)
    {
        perror("Erreur allocation mémoire");
        fclose(f);
        return NULL;
    }

    /* Deuxième parcours : remplir le tableau */
    rewind(f);

    int i = 0;

    while (fgets(ligne, sizeof(ligne), f) != NULL)
    {
        if (sscanf(ligne, "%255s %d %d %d",
                   tab_ref[i].nom,
                   &tab_ref[i].coleur_moyenne.R,
                   &tab_ref[i].coleur_moyenne.G,
                   &tab_ref[i].coleur_moyenne.B) == 4)
        {
            i++;
        }
    }

    fclose(f);

    if (i == 0)
    {
        free(tab_ref);
        return NULL;
    }

    *nb_references = i;

    return tab_ref;
}

/*********************************************************************************** */

pixel couleur_bloc(image img, int x, int y)
{
    int somme_r, somme_g, somme_b, indice;
    somme_r = somme_g = somme_b = 0;

    for (int i = y; i < y + 3; i++)
    {
        for (int j = x; j < x + 4; j++)
        {
            indice = i * img.largeur + j;
            somme_r = somme_r + img.pixels[indice].R;
            somme_g = somme_g + img.pixels[indice].G;
            somme_b = somme_b + img.pixels[indice].B;
        }
    }

    pixel p;

    p.R = somme_r / 12;
    p.G = somme_g / 12;
    p.B = somme_b / 12;

    return p;
}

/**************************************************************************************** */
int distance_couleurs(pixel p1, pixel p2)
{
    int d;
    int dr = p1.R - p2.R, dg = p1.G - p2.G, db = p1.B - p2.B;
    // On compare les distances au carré pour eviter le calcul de la racine carree.
    // Cela conserve le meme classement des couleurs.

    d = dr * dr + dg * dg + db * db;

    return d;
}
/************************************************************************************************ */

int trouver_reference_proche(pixel couleur, image_reference references[], int nb_references)
{

    if (nb_references <= 0)
    {
        return -1;
    }
    else
    {
        int distance = distance_couleurs(couleur, references[0].coleur_moyenne);
        int indice_ref = 0;
        for (int i = 1; i < nb_references; i++)
        {
            if (distance_couleurs(couleur, references[i].coleur_moyenne) < distance)
            {
                indice_ref = i;
                distance = distance_couleurs(couleur, references[i].coleur_moyenne);
            }
        }
        return indice_ref;
    }
}

/******************************************************************************************* */

int **creer_mosaique(image img, image_reference references[], int nb_references)
{

    if (img.pixels == NULL || references == NULL ||
        nb_references <= 0 || img.largeur < 4 || img.hauteur < 3)
    {
        return NULL;
    }

    int colones = img.largeur / 4;
    int lignes = img.hauteur / 3;

    int **mosaique;
    // Allocation de tableau de pointeurs
    mosaique = malloc(lignes * sizeof(int *));

    if (mosaique == NULL)
    {
        perror("Erreur d'allocation memoire!\n");
        return NULL;
    }
    // alocations des colones de matrice
    for (int i = 0; i < lignes; i++)
    {
        mosaique[i] = malloc(colones * sizeof(int));

        if (mosaique[i] == NULL)
        {
            // liberer qu'est qu'on a deja alloue
            for (int k = 0; k < i; k++)
            {
                free(mosaique[k]);
            }
            free(mosaique);
            return NULL;
        }

        for (int j = 0; j < colones; j++)
        {
            int x = j * 4;
            int y = i * 3;

            pixel p = couleur_bloc(img, x, y);
            int indice = trouver_reference_proche(p, references, nb_references);
            mosaique[i][j] = indice;
        }
    }
    return mosaique;
}
