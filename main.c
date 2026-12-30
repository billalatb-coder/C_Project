#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "image.h"
#include "mosaique.h"
#include "affichage.h"

int main(int argc, char *argv[])
{
    /* Vérifier les arguments */
    if (argc != 2)
    {
        printf("Utilisation : ./mosaique nom_image\n");
        return EXIT_FAILURE;
    }

    /* Récupérer le nom de l'image */
    const char *nom = strrchr(argv[1], '/');

    if (nom == NULL)
        nom = argv[1];
    else
        nom++;

    char nom_image[256];

    if (snprintf(nom_image, sizeof(nom_image), "%s", nom) >= (int)sizeof(nom_image))
    {
        printf("Erreur : nom de fichier trop long.\n");
        return EXIT_FAILURE;
    }

    /* Enlever l'extension éventuelle */
    char *extension = strrchr(nom_image, '.');

    if (extension != NULL)
        *extension = '\0';

    if (nom_image[0] == '\0')
    {
        printf("Erreur : nom d'image invalide.\n");
        return EXIT_FAILURE;
    }

    /* Construire le chemin de l'image préparée */
    char chemin_image[512];

    if (snprintf(chemin_image, sizeof(chemin_image),
                 "1024x768/%s.ppm", nom_image) >= (int)sizeof(chemin_image))
    {
        printf("Erreur : chemin trop long.\n");
        return EXIT_FAILURE;
    }

    /* Charger l'image de départ */
    image img = lire_image(chemin_image);

    if (img.pixels == NULL)
    {
        printf("Erreur : impossible de charger %s.\n", chemin_image);
        return EXIT_FAILURE;
    }

    if (img.largeur != 1024 || img.hauteur != 768)
    {
        printf("Erreur : l'image doit mesurer 1024x768.\n");
        free(img.pixels);
        return EXIT_FAILURE;
    }

    /* Charger les références */
    int nb_references = 0;

    image_reference *references =
        charger_references("IMAGES/pixels-images.liste",
                           &nb_references);

    if (references == NULL || nb_references <= 0)
    {
        printf("Erreur : impossible de charger les references.\n");
        free(img.pixels);
        return EXIT_FAILURE;
    }

    /* Calculer les dimensions de la mosaïque */
    int nb_lignes = img.hauteur / 3;
    int nb_colonnes = img.largeur / 4;

    printf("Image : %s\n", nom_image);
    printf("References : %d\n", nb_references);
    printf("Mosaique : %d lignes x %d colonnes\n",
           nb_lignes, nb_colonnes);

    /* Créer la mosaïque */
    int **mosaique =
        creer_mosaique(img, references, nb_references);

    if (mosaique == NULL)
    {
        printf("Erreur : impossible de creer la mosaique.\n");
        free(references);
        free(img.pixels);
        return EXIT_FAILURE;
    }

    /* Initialiser la fenêtre graphique */
    init_graphics(1024, 768);
    affiche_auto_off();

    /* Lancer le zoom automatique */
    printf("Lancement du zoom...\n");

    lancer_zoom_base(
        mosaique,
        references,
        nb_lignes,
        nb_colonnes,
        nb_references,
        1000);

    /* Libérer la mémoire */
    for (int i = 0; i < nb_lignes; i++)
        free(mosaique[i]);

    free(mosaique);
    free(references);
    free(img.pixels);

    printf("Programme termine.\n");

    return EXIT_SUCCESS;
}