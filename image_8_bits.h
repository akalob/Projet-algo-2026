#ifndef _IMAGE_8_BITS_H
#define _IMAGE_8_BITS_H

#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define boxBlur 1
#define gaussianBlur 2
#define outline 3
#define emboss 4
#define sharpen 5

typedef struct bmp8{
    unsigned char header[54]; 
    unsigned char color_table[1024]; 
    unsigned char* data; 

    unsigned int width; 
    unsigned int height; 
    unsigned int color_depth; 
    unsigned int data_size; 
} bmp8;


bmp8 *bmp8_load_image(const char *filename); 
void bmp8_save_image(const char *filename, bmp8 *image); 
bmp8 *bmp8_copy_image(bmp8 *image, const char *name); 
void bmp8_free_image(bmp8 *image); 
void bmp8_print_info(bmp8 *image); 
void bmp8_negative(bmp8 * image); 
void bmp8_brightness(bmp8 * image, int value); 
void bmp8_threshold(bmp8 * image, int threshold); 
void bmp8_applyFilter(bmp8 * image, float kernel[3][3], int kernelSize); 
void bmp8_changement_image(bmp8 * image, int kernel);
// Histogrames
unsigned int * bmp8_computeHistogram(bmp8 * image);
unsigned int * bmp8_computeCDF(unsigned int * hist);
void bmp8_equalize(bmp8 * image, unsigned int * hist_eq);
void bmp8_gestion_histo(bmp8 * image);


#endif