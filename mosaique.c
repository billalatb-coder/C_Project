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