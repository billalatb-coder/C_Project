#include "image.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static image image_test(int largeur, int hauteur)
{
    image img;
    img.largeur = largeur;
    img.hauteur = hauteur;
    img.maxval = 255;
    img.pixels = calloc((size_t)largeur * (size_t)hauteur, sizeof(pixel));
    assert(img.pixels != NULL);
    return img;
}

static void test_lire_image_ecrire_ppm(const char *repertoire)
{
    char chemin[512];
    snprintf(chemin, sizeof chemin, "%s/aller_retour.ppm", repertoire);
    image source = image_test(2, 1);
    source.pixels[0] = (pixel){10, 20, 30};
    source.pixels[1] = (pixel){40, 50, 60};
    ecrire_ppm(source, chemin);
    image lue = lire_image(chemin);
    assert(lue.largeur == 2 && lue.hauteur == 1 && lue.maxval == 255);
    assert(lue.pixels[0].R == 10 && lue.pixels[0].G == 20 && lue.pixels[0].B == 30);
    assert(lue.pixels[1].R == 40 && lue.pixels[1].G == 50 && lue.pixels[1].B == 60);
    free(source.pixels);
    free(lue.pixels);
}

static void test_lire_image_erreur(const char *repertoire)
{
    char chemin[512];
    snprintf(chemin, sizeof chemin, "%s/absent.ppm", repertoire);
    pid_t pid = fork();
    assert(pid >= 0);
    if (pid == 0) {
        (void)lire_image(chemin);
        _exit(EXIT_SUCCESS);
    }
    int statut;
    assert(waitpid(pid, &statut, 0) == pid);
    assert(WIFEXITED(statut) && WEXITSTATUS(statut) == EXIT_FAILURE);
}

static void test_recadrer(void)
{
    image source = image_test(7, 4);
    for (int i = 0; i < 28; ++i) source.pixels[i].R = i;
    image recadree = recadrer_4_3(source);
    assert(recadree.largeur == 5 && recadree.hauteur == 4);
    /* Une colonne est retirée à gauche; l'arrondi laisse deux à droite. */
    assert(recadree.pixels[0].R == 1);
    assert(recadree.pixels[5].R == 8);
    assert(recadree.pixels[19].R == 26);
    free(source.pixels);
    free(recadree.pixels);
}

static void test_redimensionner(void)
{
    image source = image_test(4, 3);
    for (int i = 0; i < 12; ++i) source.pixels[i].R = i;
    image grande = redimensionner_image(source);
    assert(grande.largeur == 1024 && grande.hauteur == 768);
    assert(grande.pixels[0].R == 0);
    assert(grande.pixels[1].R == 0);
    assert(grande.pixels[256].R == 1);
    assert(grande.pixels[256 * 1024].R == 4);
    free(source.pixels);
    free(grande.pixels);
}

static void test_reduire(void)
{
    image source = image_test(2, 2);
    source.pixels[0] = (pixel){0, 4, 8};
    source.pixels[1] = (pixel){1, 5, 9};
    source.pixels[2] = (pixel){2, 6, 10};
    source.pixels[3] = (pixel){3, 7, 11};
    image petite = reduire_image(source);
    assert(petite.largeur == 1 && petite.hauteur == 1);
    assert(petite.pixels[0].R == 1 && petite.pixels[0].G == 5 && petite.pixels[0].B == 9);
    free(source.pixels);
    free(petite.pixels);
}

static void test_couleur_moyenne_et_enregistrement(const char *repertoire)
{
    char chemin[512], ligne[128];
    snprintf(chemin, sizeof chemin, "%s/moyenne.txt", repertoire);
    image source = image_test(2, 1);
    source.pixels[0] = (pixel){0, 10, 20};
    source.pixels[1] = (pixel){3, 11, 22};
    pixel moyenne = coleur_moyenne(source);
    assert(moyenne.R == 1 && moyenne.G == 10 && moyenne.B == 21);
    FILE *fichier = fopen(chemin, "w");
    assert(fichier != NULL);
    enregistrer_coleurs_moyennes("test", source, fichier);
    enregistrer_coleurs_moyennes("ignore", source, NULL);
    assert(fclose(fichier) == 0);
    fichier = fopen(chemin, "r");
    assert(fichier != NULL && fgets(ligne, sizeof ligne, fichier) != NULL);
    assert(strcmp(ligne, "test 1 10 21\n") == 0);
    assert(fclose(fichier) == 0);
    free(source.pixels);
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    test_lire_image_ecrire_ppm(argv[1]);
    test_lire_image_erreur(argv[1]);
    test_recadrer();
    test_redimensionner();
    test_reduire();
    test_couleur_moyenne_et_enregistrement(argv[1]);
    puts("test_image: tous les tests sont passes");
    return EXIT_SUCCESS;
}
