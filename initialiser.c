#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

const char *chemin_projet = "/home/billalatb/Desktop/IN316_BILLAL_ATBATA";
char commande[1024];
void creer_dossier(); // Creation de base_ppm et tout les dossiers 1024x768..4x3
void convertir_ppm(); // conversion de tout les images en format ppm
int main()
{
    creer_dossier();
    convertir_ppm();
    return 0;
}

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