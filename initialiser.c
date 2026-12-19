#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
int main()
{
    mkdir("/home/billalatb/Desktop/IN316_BILLAL_ATBATA/BASE_PPM", 0777); // Creer le dossier PPM
    int largeur = 1024, hauteur = 768;
    char nom_dossier[256];
    char commande[256];
    while (largeur >= 4 && hauteur >= 3)
    {
        sprintf(nom_dossier, "%d*%d", largeur, hauteur);
        sprintf(commande,)
        mkdir("/home/billalatb/Desktop/IN316_BILLAL_ATBATA", 0777);
        largeur = largeur / 2;
        hauteur = hauteur / 2;
    }
}