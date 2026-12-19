#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
int main()
{
    char *chemin_projet = "/home/billalatb/Desktop/IN316_BILLAL_ATBATA";
    char commande[256];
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
    return 0;
}