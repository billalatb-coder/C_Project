#include "image.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

extern const char *chemin_projet;
void creer_dossier(void);
void convertir_ppm(void);
void traiter_images(void);

static void chemin(char *sortie, size_t taille, const char *racine, const char *suite)
{
    int n = snprintf(sortie, taille, "%s/%s", racine, suite);
    assert(n > 0 && (size_t)n < taille);
}

static void verifier_taille(const char *racine, const char *dossier, int largeur, int hauteur)
{
    char nom[512];
    snprintf(nom, sizeof nom, "%s/%s/essai.ppm", racine, dossier);
    image img = lire_image(nom);
    assert(img.largeur == largeur && img.hauteur == hauteur);
    free(img.pixels);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    chemin_projet = argv[1];
    char nom[512];
    chemin(nom, sizeof nom, chemin_projet, "IMAGES");
    assert(mkdir(nom, 0777) == 0);
    chemin(nom, sizeof nom, chemin_projet, "IMAGES/BASE");
    assert(mkdir(nom, 0777) == 0);
    chemin(nom, sizeof nom, chemin_projet, "IMAGES/BASE/essai.ppm");
    FILE *f = fopen(nom, "w");
    assert(f != NULL);
    fputs("P3\n4 3\n255\n", f);
    for (int i = 0; i < 12; ++i) fprintf(f, "%d %d %d\n", i * 10, 100, 200);
    assert(fclose(f) == 0);

    creer_dossier();
    creer_dossier(); /* Vérifie aussi que les dossiers déjà présents sont acceptés. */
    convertir_ppm();
    chemin(nom, sizeof nom, chemin_projet, "BASE_PPM/essai.ppm");
    image convertie = lire_image(nom);
    assert(convertie.largeur == 4 && convertie.hauteur == 3);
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
    f = fopen(nom, "r");
    assert(f != NULL);
    char ligne[128];
    assert(fgets(ligne, sizeof ligne, f) != NULL);
    assert(strcmp(ligne, "essai 55 100 200\n") == 0);
    assert(fgets(ligne, sizeof ligne, f) == NULL);
    assert(fclose(f) == 0);
    puts("test_initialiser: conversion et traitement complet passes");
    return EXIT_SUCCESS;
}
