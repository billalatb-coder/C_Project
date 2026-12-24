#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int echecs = 0;

static void verifier(int condition, const char *nom_test)
{
    if (condition)
        printf("Réussi : %s\n", nom_test);
    else {
        printf("Échoué : %s\n", nom_test);
        echecs++;
    }
}

static image image_test(int largeur, int hauteur)
{
    image img;
    img.largeur = largeur;
    img.hauteur = hauteur;
    img.maxval = 255;
    img.pixels = calloc((size_t)largeur * (size_t)hauteur, sizeof(pixel));
    if (img.pixels == NULL) {
        fprintf(stderr, "Impossible de créer les pixels de test\n");
        exit(EXIT_FAILURE);
    }
    return img;
}

static void test_lire_et_ecrire(const char *repertoire)
{
    char chemin[512];
    snprintf(chemin, sizeof chemin, "%s/aller_retour.ppm", repertoire);
    image source = image_test(2, 1);
    source.pixels[0] = (pixel){10, 20, 30};
    source.pixels[1] = (pixel){40, 50, 60};
    ecrire_ppm(source, chemin);

    image lue = lire_image(chemin);
    int bon = lue.largeur == 2 && lue.hauteur == 1 &&
              lue.pixels[0].R == 10 && lue.pixels[0].G == 20 && lue.pixels[0].B == 30 &&
              lue.pixels[1].R == 40 && lue.pixels[1].G == 50 && lue.pixels[1].B == 60;
    verifier(bon, "écrire puis relire un petit PPM");
    free(source.pixels);
    free(lue.pixels);
}

static void test_recadrer(void)
{
    image source = image_test(7, 4);
    for (int i = 0; i < 28; i++) source.pixels[i].R = i;
    image resultat = recadrer_4_3(source);
    int bon = resultat.largeur == 5 && resultat.hauteur == 4 &&
              resultat.pixels[0].R == 1 && resultat.pixels[5].R == 8 &&
              resultat.pixels[19].R == 26;
    verifier(bon, "recadrer au centre et garder les bons pixels");
    free(source.pixels);
    free(resultat.pixels);
}

static void test_redimensionner(void)
{
    image source = image_test(4, 3);
    for (int i = 0; i < 12; i++) source.pixels[i].R = i;
    image resultat = redimensionner_image(source);
    int bon = resultat.largeur == 1024 && resultat.hauteur == 768 &&
              resultat.pixels[0].R == 0 && resultat.pixels[256].R == 1 &&
              resultat.pixels[256 * 1024].R == 4;
    verifier(bon, "redimensionner en 1024x768");
    free(source.pixels);
    free(resultat.pixels);
}

static void test_reduire(void)
{
    image source = image_test(2, 2);
    source.pixels[0] = (pixel){0, 4, 8};
    source.pixels[1] = (pixel){1, 5, 9};
    source.pixels[2] = (pixel){2, 6, 10};
    source.pixels[3] = (pixel){3, 7, 11};
    image resultat = reduire_image(source);
    int bon = resultat.largeur == 1 && resultat.hauteur == 1 &&
              resultat.pixels[0].R == 1 && resultat.pixels[0].G == 5 &&
              resultat.pixels[0].B == 9;
    verifier(bon, "moyenner les quatre pixels d'un bloc 2x2");
    free(source.pixels);
    free(resultat.pixels);
}

static void test_moyenne_et_fichier(const char *repertoire)
{
    char chemin[512], ligne[128];
    snprintf(chemin, sizeof chemin, "%s/moyenne.txt", repertoire);
    image source = image_test(2, 1);
    source.pixels[0] = (pixel){0, 10, 20};
    source.pixels[1] = (pixel){3, 11, 22};
    pixel moyenne = coleur_moyenne(source);
    verifier(moyenne.R == 1 && moyenne.G == 10 && moyenne.B == 21,
             "calculer la moyenne RGB");

    FILE *fichier = fopen(chemin, "w");
    if (fichier == NULL) {
        verifier(0, "ouvrir le fichier temporaire de moyenne");
        free(source.pixels);
        return;
    }
    enregistrer_coleurs_moyennes("test", source, fichier);
    fclose(fichier);
    fichier = fopen(chemin, "r");
    int bon = fichier != NULL && fgets(ligne, sizeof ligne, fichier) != NULL &&
              strcmp(ligne, "test 1 10 21\n") == 0;
    verifier(bon, "écrire le nom et les trois moyennes dans le fichier");
    if (fichier != NULL) fclose(fichier);
    free(source.pixels);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Utilisation : test_image dossier_temporaire\n");
        return EXIT_FAILURE;
    }
    test_lire_et_ecrire(argv[1]);
    test_recadrer();
    test_redimensionner();
    test_reduire();
    test_moyenne_et_fichier(argv[1]);
    printf("Bilan : %d échec(s)\n", echecs);
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
