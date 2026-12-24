#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include "image.h"

const char *chemin_projet = "/home/billalatb/Desktop/IN316_BILLAL_ATBATA"; // Changer selon le chemin de projet dans votre PC

char commande[1024];
void creer_dossier(); // Creation de base_ppm et tout les dossiers 1024x768..4x3
void convertir_ppm(); // conversion de tout les images en format ppm
void traiter_images();
/*********************main**************************************************** */

int main()
{
    creer_dossier();
    convertir_ppm();
    traiter_images();
    return 0;
}

/*implementation des fonctions: ************************************************/
void creer_dossier()
{

    sprintf(commande, "%s/BASE_PPM", chemin_projet);
    mkdir(commande, 0777); // Creer le dossier PPM

    int largeur = 1024, hauteur = 768;

    while (largeur >= 4 && hauteur >= 3)
    {
        sprintf(commande, "%s/%dx%d", chemin_projet, largeur, hauteur);
        mkdir(commande, 0777);
        largeur = largeur / 2;
        hauteur = hauteur / 2;
    }
}

void convertir_ppm()

{
    char nom_fichier[256];
    char nom_ppm[256];
    char *extension;
    sprintf(commande, "%s/IMAGES/BASE", chemin_projet);
    DIR *dossier = opendir(commande);
    if (dossier == NULL)
    {
        perror("Erreur opendir");
        return;
    }
    struct dirent *entree;

    while ((entree = readdir(dossier)) != NULL)
    {
        if (strcmp(entree->d_name, ".") != 0 && strcmp(entree->d_name, "..") != 0)
        {
            strcpy(nom_fichier, entree->d_name);
            strcpy(nom_ppm, nom_fichier);
            extension = strrchr(nom_ppm, '.');
            if (extension == NULL) // SI le fichier ne contient pas d'extension on l'ignore
            {
                continue;
            }
            strcpy(extension, ".ppm");
            sprintf(commande, "magick \"%s/IMAGES/BASE/%s\" -compress none \"%s/BASE_PPM/%s\"", chemin_projet, nom_fichier, chemin_projet, nom_ppm);
            system(commande);
        }
    }
    closedir(dossier);
}

/*************************************************************************** */
void traiter_images()
{
    sprintf(commande, "%s/BASE_PPM", chemin_projet);
    DIR *dossier = opendir(commande);

    if (dossier == NULL)
    {
        perror("Erreur opendir");
        exit(EXIT_FAILURE);
    }

    struct dirent *entree;
    image img;
    image temp_img; // pour liberer l'ancienne aloccation de memoire a chaque traitement
    char *extension;

    sprintf(commande, "%s/IMAGES/pixels-images.liste", chemin_projet);
    FILE *f = fopen(commande, "w");

    if (f == NULL)
    {
        perror("Erreur ouverture pixels-images.liste");
        closedir(dossier);
        exit(EXIT_FAILURE);
    }

    while ((entree = readdir(dossier)) != NULL)
    {
        if ((strcmp(entree->d_name, ".") == 0) || (strcmp(entree->d_name, "..") == 0))
        {
            continue; // Pour ne pas traiter les dossier . et .. comme des images
        }

        extension = strrchr(entree->d_name, '.');

        if (extension == NULL || strcmp(extension, ".ppm") != 0) // verifier ce le fichier est bien un .ppm
        {
            continue;
        }
        /*******************Rcadrer en format 4:3************************/

        sprintf(commande, "%s/BASE_PPM/%s", chemin_projet, entree->d_name);
        img = lire_image(commande);   // Charger l'image dans la memoire
        temp_img = recadrer_4_3(img); // recadrer l'image est garder le resultat dans temp
        free(img.pixels);             // liberer les pixels d l'image originale

        /*********************Transformer en 1024x768******************************** */

        img = temp_img;
        temp_img = redimensionner_image(img); // transformer en fromat 1024x768
        free(img.pixels);
        img = temp_img;

        sprintf(commande, "%s/1024x768/%s", chemin_projet, entree->d_name);
        ecrire_ppm(img, commande);

        /*****************************reduire de 1024x768.....4x3****************** */
        for (int k = 0; k < 8; k++)
        {
            temp_img = reduire_image(img);
            free(img.pixels);
            img = temp_img;
            sprintf(commande, "%s/%dx%d/%s", chemin_projet, img.largeur, img.hauteur, entree->d_name);
            ecrire_ppm(img, commande);
        }

        /*********************stocker les nom et les coleurs moyennes dans pixels-images************ */

        // retirer l'extension
        char nom[256];
        strcpy(nom, entree->d_name);
        extension = strrchr(nom, '.');
        if (extension != NULL)
        {
            *extension = '\0';
        }

        enregistrer_coleurs_moyennes(nom, img, f);
        free(img.pixels);
    }
    fclose(f);
    closedir(dossier);
}