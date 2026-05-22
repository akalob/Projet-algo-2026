#include "image_8_bits.h"

void bmp8_load_image(const char *filename) {
    FILE *fichier_1 = fopen(filename, "rb");
    if (fichier_1 == NULL){
        // errno est automatiquement modifié
        return; // si le fichier n'a pas pu être ouvert, on retourne une erreur
    }
    bmp8 *image = malloc(sizeof(bmp8));
    if (image == NULL){
        fclose(fichier_1);
        // errno est automatiquement modifié
        return; // si la mémoire n'a pas pu être allouée, on retourne une erreur
    }
    size_t nbr_lu = fread(&(image->header), sizeof(image->header), 1, fichier_1); // 
    if (nbr_lu < 1){
        free (image);
        fclose(fichier_1);
        errno = EIO; // EIO signifie que l'entrée/sortie a échoué, mais dans ce cas, on peut l'utiliser pour dire que la lecture de l'en tête a échoué
        return; // si la lecture de l'en tête a échoué, on retourne une erreur
    }
    if (image->header[0] != 'B' || image->header[1] != 'M'){
        free (image);
        fclose(fichier_1);
        errno = ENOEXEC; // ENOEXCEC signifie que le fichier n'est pas exécutable, mais dans ce cas, on peut l'utiliser pour dire que le fichier n'est pas une image bmp
        return; // si le fichier n'est pas une image bmp, on retourne une erreur
    }
    image->color_depth = *((unsigned short *)&image->header[28]);
    if (image->color_depth != 8){
        free (image);
        fclose(fichier_1);
        errno = ENOEXEC;
        return; // si la profondeur de couleur n'est pas de 8 bits, on retourne une erreur
    }
    image->width = *((unsigned int *)&image->header[18]);
    image->height = *((unsigned int *)&image->header[22]);
    image->data_size = *((unsigned int *)&image->header[34]); // la taille des données de l'image est stockée à l'offset 34 de l'en tête, et elle est de 4 octets, donc on cast l'adresse avec un unsigned int pour la lire
}