#ifndef IMAGE_H
#define IMAGE_H
#include <stdio.h>
typedef struct
{
    int R;
    int G;
    int B;
} pixel;

typedef struct
{
    int largeur;
    int hauteur;
    int maxval;
    pixel *pixels; // tableau de pixels de frome R0 G0 B0 R1 G1 B1 R2 G2 B2 ...
} image;
/*
 * lire_image : lit un fichier PPM texte P3 et alloue son tableau de pixels.
 * Argument : nom_fichier, chemin d'un PPM P3 valide sans commentaires.
 * Retour : image lue; img.pixels appartient à l'appelant, qui doit le libérer.
 * Effets : lit un fichier; appelle exit(EXIT_FAILURE) si le fichier ou son
 * contenu ne peut pas être lu.
 * Test : relire un petit P3 connu et vérifier dimensions et pixels; vérifier
 * qu'un chemin absent fait terminer le processus en échec.
 */
image lire_image(const char *nom_fichier);

/*
 * recadrer_4_3 : copie au centre la plus grande zone entière au format 4:3.
 * Argument : image valide, pixels non NULL et assez grande pour que les
 * dimensions calculées du recadrage soient positives.
 * Retour : nouvelle image allouée; l'appelant libère son tableau. L'image
 * reçue n'est pas modifiée et reste à la charge de l'appelant.
 * Effets : allocation mémoire; exit(EXIT_FAILURE) si l'allocation échoue.
 * Test : recadrer une image dont chaque pixel est distinct et vérifier la
 * taille ainsi que les pixels conservés.
 */
image recadrer_4_3(image img);

/*
 * redimensionner_image : produit une image 1024x768 par échantillonnage du
 * pixel source correspondant (indices entiers, sans interpolation).
 * Argument : image valide au format 4:3, dimensions positives, pixels valides.
 * Retour : nouvelle image allouée; l'appelant doit libérer ses pixels.
 * Effets : allocation mémoire; exit(EXIT_FAILURE) si l'allocation échoue.
 * Test : agrandir une petite image avec des couleurs distinctes et contrôler
 * la taille et quelques positions calculées avec les formules du code.
 */
image redimensionner_image(image img);

/*
 * ecrire_ppm : écrit img au format P3 dans nom_fichier.
 * Arguments : image valide et chemin ouvrable en écriture.
 * Retour : aucun. L'image reste à la charge de l'appelant.
 * Effets : crée ou écrase le fichier; exit(EXIT_FAILURE) si fopen échoue.
 * Test : écrire une petite image puis la relire avec lire_image.
 */
void ecrire_ppm(image img, const char *nom_fichier);

/*
 * reduire_image : divise largeur et hauteur par deux et moyenne chaque bloc
 * source 2x2 (division entière) pour chaque composante RGB.
 * Argument : image valide, dimensions positives et paires, pixels non NULL.
 * Retour : nouvelle image allouée; l'appelant doit libérer ses pixels.
 * Effets : allocation mémoire; exit(EXIT_FAILURE) si l'allocation échoue.
 * Test : réduire un 2x2 de couleurs connues et vérifier la moyenne entière.
 */
image reduire_image(image img);

/*
 * coleur_moyenne : calcule les moyennes entières R, G et B des pixels.
 * Argument : image valide, dimensions positives et pixels non NULL.
 * Retour : pixel contenant les trois moyennes; aucune allocation.
 * Effets : aucun effet sur l'image.
 * Test : calculer la moyenne d'un petit tableau de valeurs connues.
 */
pixel coleur_moyenne(image img);

/*
 * enregistrer_coleurs_moyennes : écrit « nom R G B » suivi d'un saut de ligne.
 * Arguments : nom sans extension, image valide et flux déjà ouvert.
 * Retour : aucun; si fichier vaut NULL, la fonction ne fait rien.
 * Effets : écrit dans fichier; ne ferme pas le flux et ne vérifie pas les
 * erreurs d'écriture.
 * Test : écrire dans un fichier temporaire, le fermer puis vérifier la ligne.
 */
void enregistrer_coleurs_moyennes(const char *nom, image img, FILE *fichier);
#endif
