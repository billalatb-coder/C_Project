#include "image.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

extern const char *chemin_projet;
void creer_dossier(void);
void convertir_ppm(void);
void traiter_images(void);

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

static void chemin(char *sortie, size_t taille, const char *racine, const char *suite)
{
    snprintf(sortie, taille, "%s/%s", racine, suite);
}

static void verifier_taille(const char *racine, const char *dossier, int largeur, int hauteur)
{
    char nom[512];
    chemin(nom, sizeof nom, racine, dossier);
    strncat(nom, "/essai.ppm", sizeof nom - strlen(nom) - 1);
    image img = lire_image(nom);
    int bon = img.largeur == largeur && img.hauteur == hauteur;
    verifier(bon, dossier);
    free(img.pixels);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Utilisation : test_initialiser dossier_temporaire\n");
        return EXIT_FAILURE;
    }
    chemin_projet = argv[1];
    char nom[512];
    chemin(nom, sizeof nom, chemin_projet, "IMAGES");
    if (mkdir(nom, 0777) != 0) {
        perror("Création de IMAGES");
        return EXIT_FAILURE;
    }
    chemin(nom, sizeof nom, chemin_projet, "IMAGES/BASE");
    if (mkdir(nom, 0777) != 0) {
        perror("Création de IMAGES/BASE");
        return EXIT_FAILURE;
    }
    chemin(nom, sizeof nom, chemin_projet, "IMAGES/BASE/essai.ppm");
    FILE *fichier = fopen(nom, "w");
    if (fichier == NULL) {
        perror("Création de l'image temporaire");
        return EXIT_FAILURE;
    }
    fprintf(fichier, "P3\n4 3\n255\n");
    for (int i = 0; i < 12; i++) fprintf(fichier, "%d 100 200\n", i * 10);
    fclose(fichier);

    creer_dossier();
    creer_dossier();
    const char *dossiers[] = {"BASE_PPM", "1024x768", "512x384", "256x192",
                              "128x96", "64x48", "32x24", "16x12", "8x6", "4x3"};
    int dossiers_ok = 1;
    for (int i = 0; i < 10; i++) {
        chemin(nom, sizeof nom, chemin_projet, dossiers[i]);
        struct stat infos;
        if (stat(nom, &infos) != 0 || !S_ISDIR(infos.st_mode)) dossiers_ok = 0;
    }
    verifier(dossiers_ok, "création des dossiers, y compris s'ils existent déjà");
    convertir_ppm();
    chemin(nom, sizeof nom, chemin_projet, "BASE_PPM/essai.ppm");
    image convertie = lire_image(nom);
    verifier(convertie.largeur == 4 && convertie.hauteur == 3, "conversion ImageMagick");
    free(convertie.pixels);

    traiter_images();
    verifier_taille(chemin_projet, "1024x768", 1024, 768);
    verifier_taille(chemin_projet, "512x384", 512, 384);
    verifier_taille(chemin_projet, "256x192", 256, 192);
    verifier_taille(chemin_projet, "128x96", 128, 96);
    verifier_taille(chemin_projet, "64x48", 64, 48);
    verifier_taille(chemin_projet, "32x24", 32, 24);
    verifier_taille(chemin_projet, "16x12", 16, 12);
    verifier_taille(chemin_projet, "8x6", 8, 6);
    verifier_taille(chemin_projet, "4x3", 4, 3);

    chemin(nom, sizeof nom, chemin_projet, "IMAGES/pixels-images.liste");
    fichier = fopen(nom, "r");
    char ligne[128];
    int bon = fichier != NULL && fgets(ligne, sizeof ligne, fichier) != NULL &&
              strcmp(ligne, "essai 55 100 200\n") == 0;
    verifier(bon, "ligne exacte dans pixels-images.liste");
    if (fichier != NULL) fclose(fichier);
    printf("Bilan : %d échec(s)\n", echecs);
    return echecs == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
