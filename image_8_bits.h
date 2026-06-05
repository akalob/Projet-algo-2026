#ifndef _IMAGE_8_BITS_H
#define _IMAGE_8_BITS_H

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

#define boxBlur 1
#define gaussianBlur 2
#define outline 3
#define emboss 4
#define sharpen 5

typedef struct bmp8{
    unsigned char header[54]; // Pour stocker l'en tête (l'ordinateur doit savoir si on parle d'une image bmp, d'un fichier musique ect)
    unsigned char color_table[1024]; // Pour stocker la table de couleur (pour les images 8 bits, il y a 256 couleurs possibles, et chaque couleur est définie par 4 octets : rouge, vert, bleu et un octet de remplissage)
    unsigned char* data; // Pour stocker les données de l'image (les pixels)

    unsigned int width; // Pour stocker la largeur de l'image
    unsigned int height; // Pour stocker la hauteur de l'image
    unsigned int color_depth; // Pour stocker la profondeur de couleur (pour les images 8 bits, la profondeur de couleur est de 8 bits, ce qui signifie que chaque pixel est représenté par 1 octet)
    unsigned int data_size; // Pour stocker la taille des données de l'image (le nombre de pixels multiplié par la profondeur de couleur, plus les éventuels octets de remplissage pour que chaque ligne de pixels soit un multiple de 4 octets)
} bmp8;


bmp8 *bmp8_load_image(const char *filename); // Pour charger une image à partir d'un fichier
void bmp8_save_image(const char *filename, bmp8 *image); // Pour sauvegarder une image dans un fichier
bmp8 *bmp8_copy_image(bmp8 *image); // Pour copier une image (créer une nouvelle image avec les mêmes données que l'image d'origine)
void bmp8_free_image(bmp8 *image); // Pour libérer la mémoire allouée
void bmp8_print_info(bmp8 *image); // Pour afficher les informations de l'image (largeur, hauteur, profondeur de couleur, taille des données)
void bmp8_negative(bmp8 * image); // Pour appliquer un filtre de négatif à l'image (inverser les couleurs)
void bmp8_brightness(bmp8 * image, int value); // Pour appliquer un filtre de luminosité à l'image (augmenter ou diminuer la luminosité de l'image en ajoutant une valeur à chaque pixel, la valeur peut être positive pour augmenter la luminosité ou négative pour la diminuer)
void bmp8_threshold(bmp8 * image, int threshold); // Pour appliquer un filtre de seuillage à l'image (transformer l'image en une image binaire en comparant chaque pixel à un seuil, si le pixel est supérieur au seuil, il devient blanc, sinon il devient noir)
void bmp8_applyFilter(bmp8 * image, float ** kernel, int kernelSize); // Pour appliquer un filtre de convolution à l'image (appliquer un noyau de convolution à l'image pour effectuer des opérations telles que le flou, le contour, etc. Le noyau de convolution est une matrice de coefficients qui est appliquée à chaque pixel de l'image en multipliant les coefficients du noyau par les pixels voisins et en sommant les résultats pour obtenir la nouvelle valeur du pixel)
void bmp8_changement_image (bmp8 * image, int kernel);

#endif