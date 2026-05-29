#include "image_24_bits.h"

pixel ** bmp24_allocateDataPixels (int width, int height){
    pixel ** p = malloc(height * sizeof(pixel *));
    if (p == NULL){
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocate : %s\n", strerror(errno));
        return NULL;
    }
    for (int i = 0; i < height; i++){
        p[i] = malloc(width * sizeof(pixel));
        if (p[i] == NULL){
            fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocateDataPixels : %s\n", strerror(errno));
            for (int j = 0; j < i; j++){
                free(p[j]);
            }
            free(p);
            return NULL;
        }
    }
    return p;
}

void bmp24_freeDataPixels (pixel ** pixels, int height){
    if (pixels == NULL){
        return;
    }
    for (int i = 0; i < height; i++){
        free(pixels[i]);
    }
    free(pixels);
}