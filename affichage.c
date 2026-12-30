#include "affichage.h"
#include "mosaique.h"

void afficher_image(image img, int x_depart, int y_depart)
{
    for (int y = 0; y < img.hauteur; y++)
    {
        for (int x = 0; x < img.largeur; x++)
        {
            pixel p = img.pixels[y * img.largeur + x];

            POINT position = {x_depart + x, y_depart + y};

            COULEUR couleur = couleur_RGB(p.R, p.G, p.B);

            draw_pixel(position, couleur);
        }
    }
}

/*************************************************************** */

int afficher_mosaique(int **mosaique,
                      image_reference references[],
                      int nb_lignes,
                      int nb_colonnes,
                      int nb_references)
{
    if (mosaique == NULL || references == NULL ||
        nb_lignes <= 0 || nb_colonnes <= 0 ||
        nb_references <= 0)
    {
        return 0;
    }

    /* Vérifier les indices de la matrice */
    for (int i = 0; i < nb_lignes; i++)
    {
        if (mosaique[i] == NULL)
            return 0;

        for (int j = 0; j < nb_colonnes; j++)
        {
            int indice = mosaique[i][j];

            if (indice < 0 || indice >= nb_references)
                return 0;
        }
    }

    /* Charger les petites images une seule fois */
    image *images = malloc(nb_references * sizeof(image));

    if (images == NULL)
        return 0;

    int nb_chargees = 0;

    for (int k = 0; k < nb_references; k++)
    {
        char chemin[512];

        snprintf(chemin, sizeof(chemin),
                 "4x3/%s.ppm", references[k].nom);

        images[k] = lire_image(chemin);

        if (images[k].pixels == NULL ||
            images[k].largeur != 4 ||
            images[k].hauteur != 3)
        {
            if (images[k].pixels != NULL)
                free(images[k].pixels);

            for (int q = 0; q < nb_chargees; q++)
                free(images[q].pixels);

            free(images);
            return 0;
        }

        nb_chargees++;
    }

    /* Afficher les images à leur emplacement */
    for (int i = 0; i < nb_lignes; i++)
    {
        for (int j = 0; j < nb_colonnes; j++)
        {
            int indice = mosaique[i][j];

            afficher_image(images[indice], j * 4, i * 3);
        }
    }

    /* Libérer la mémoire */
    for (int k = 0; k < nb_references; k++)
        free(images[k].pixels);

    free(images);

    return 1;
}

/************************************************************************* */

zone_mosaique calculer_zone_centrale(zone_mosaique zone_actuelle)
{
    zone_mosaique nouvelle_zone;

    nouvelle_zone.nb_lignes = zone_actuelle.nb_lignes / 2; // consrver la moitie de la ligne
    nouvelle_zone.nb_colonnes = zone_actuelle.nb_colonnes / 2;

    nouvelle_zone.ligne_depart =
        zone_actuelle.ligne_depart + zone_actuelle.nb_lignes / 4;

    nouvelle_zone.colonne_depart =
        zone_actuelle.colonne_depart + zone_actuelle.nb_colonnes / 4;

    return nouvelle_zone;
}
/********************************************************************** */
int afficher_zone_mosaique(
    int **mosaique,
    image_reference references[],
    int nb_lignes_mosaique,
    int nb_colonnes_mosaique,
    int nb_references,
    zone_mosaique zone,
    int largeur_piece,
    int hauteur_piece)
{
    if (mosaique == NULL || references == NULL ||
        nb_lignes_mosaique <= 0 || nb_colonnes_mosaique <= 0 ||
        nb_references <= 0 ||
        largeur_piece <= 0 || hauteur_piece <= 0)
    {
        return 0;
    }

    // Vérifier que la zone est dans les limites de la matrice
    if (zone.ligne_depart < 0 ||
        zone.colonne_depart < 0 ||
        zone.nb_lignes <= 0 ||
        zone.nb_colonnes <= 0 ||
        zone.ligne_depart > nb_lignes_mosaique ||
        zone.colonne_depart > nb_colonnes_mosaique ||
        zone.nb_lignes > nb_lignes_mosaique - zone.ligne_depart ||
        zone.nb_colonnes > nb_colonnes_mosaique - zone.colonne_depart)
    {
        return 0;
    }

    /* Tableau qui mémorisera les images chargées */
    image *images = calloc(nb_references, sizeof(image));

    if (images == NULL)
        return 0;

    // Parcourir la zone et charger les images nécessaires
    for (int i = zone.ligne_depart;
         i < zone.ligne_depart + zone.nb_lignes; i++)
    {
        if (mosaique[i] == NULL)
            goto erreur;

        for (int j = zone.colonne_depart;
             j < zone.colonne_depart + zone.nb_colonnes; j++)
        {
            int indice = mosaique[i][j];

            if (indice < 0 || indice >= nb_references)
                goto erreur;

            /// Charger une référence uniquement si elle ne l'est pas déjà
            if (images[indice].pixels == NULL)
            {
                char chemin[512];

                snprintf(chemin, sizeof(chemin),
                         "%dx%d/%s.ppm",
                         largeur_piece,
                         hauteur_piece,
                         references[indice].nom);

                images[indice] = lire_image(chemin);

                if (images[indice].pixels == NULL ||
                    images[indice].largeur != largeur_piece ||
                    images[indice].hauteur != hauteur_piece)
                {
                    goto erreur;
                }
            }
        }
    }

    // Dessiner les images dans la fenêtre
    for (int i = zone.ligne_depart;
         i < zone.ligne_depart + zone.nb_lignes; i++)
    {
        for (int j = zone.colonne_depart;
             j < zone.colonne_depart + zone.nb_colonnes; j++)
        {
            int indice = mosaique[i][j];

            int x = (j - zone.colonne_depart) * largeur_piece;
            int y = (i - zone.ligne_depart) * hauteur_piece;

            afficher_image(images[indice], x, y);
        }
    }

    // Libérer les images chargées
    for (int k = 0; k < nb_references; k++)
        free(images[k].pixels);

    free(images);

    return 1;

erreur:

    for (int k = 0; k < nb_references; k++)
        free(images[k].pixels);

    free(images);

    return 0;
}

/******************************************************************************* */
void lancer_zoom_base(
    int **mosaique,
    image_reference references[],
    int nb_lignes,
    int nb_colonnes,
    int nb_references,
    int delai_ms)
{
    while (1)
    {
        /* Revenir au niveau initial */
        zone_mosaique zone = {0, 0, nb_lignes, nb_colonnes};

        int largeur_piece = 4;
        int hauteur_piece = 3;

        /* Parcourir les 9 niveaux de zoom */
        for (int niveau = 0; niveau < 9; niveau++)
        {
            int resultat = afficher_zone_mosaique(
                mosaique,
                references,
                nb_lignes,
                nb_colonnes,
                nb_references,
                zone,
                largeur_piece,
                hauteur_piece);

            if (resultat == 0)
            {
                printf("Erreur pendant le zoom.\n");
                return;
            }

            affiche_all();

            attendre(delai_ms);

            /* Vérifier si l'utilisateur appuie sur Echap */
            if (get_key() == 27)
                return;

            /* Préparer le niveau suivant */
            if (niveau < 8)
            {
                zone = calculer_zone_centrale(zone);

                largeur_piece *= 2;
                hauteur_piece *= 2;
            }
        }
    }
}