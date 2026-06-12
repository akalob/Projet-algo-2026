#ifndef _IMAGE_24_BITS_H
#define _IMAGE_24_BITS_H


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <stdint.h>
#include "image_8_bits.h"

// Constantes pour les offsets des champs de l'en-tête BMP
#define BITMAP_MAGIC 0x00 // offset 0
#define BITMAP_SIZE 0x02 // offset 2
#define BITMAP_OFFSET 0x0A // offset 10
#define BITMAP_INFO 0x0E //  offset 14
#define BITMAP_WIDTH 0x12 // offset 18
#define BITMAP_HEIGHT 0x16 // offset 22
#define BITMAP_DEPTH 0x1C // offset 28
#define BITMAP_SIZE_RAW 0x22 // offset 34
// Constante pour le type de fichier BMP
#define BMP_TYPE 0x4D42 // 'BM' en hexadécimal
// Constantes pour les tailles des champs de l'en-tête BMP
#define HEADER_SIZE 0x0E // 14 octets
#define INFO_SIZE 0x28 // 40 octets
// Constantes pour les valeurs de profondeur de couleur
#define DEFAULT_DEPTH 0x18 // 24

#define boxBlur 1
#define gaussianBlur 2
#define outline 3
#define emboss 4
#define sharpen 5

typedef struct {
uint8_t red;
uint8_t green;
uint8_t blue;
} pixel;

typedef struct {
float y;
float u;
float v;
} yuv;


typedef struct {
    uint16_t type;
    uint32_t size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t offset;
} __attribute__((packed)) bmp_header; // <-- AJOUTÉ ICI

typedef struct {
    uint32_t size;
    int32_t width;
    int32_t height;
    uint16_t planes;
    uint16_t bits;
    uint32_t compression;
    uint32_t imagesize;
    int32_t xresolution;
    int32_t yresolution;
    uint32_t ncolors;
    uint32_t importantcolors;
} __attribute__((packed)) bmp_info; // <-- AJOUTÉ ICI

typedef struct {
bmp_header header;
bmp_info header_info;
int width;
int height;
int colorDepth;
pixel **data;
} bmp24;

pixel ** bmp24_allocateDataPixels (int width, int height);
void bmp24_freeDataPixels (pixel ** pixels, int height);
bmp24 * bmp24_allocate (int width, int height, int colorDepth);
void bmp24_free (bmp24 * image);
void file_rawRead (uint32_t position, void * buffer, uint32_t size, size_t n, FILE * file);
void file_rawWrite (uint32_t position, void * buffer, uint32_t size, size_t n, FILE * file);
void bmp24_readPixelValue (bmp24 * image, int x, int y, FILE * file);
void bmp24_readPixelData (bmp24 * image, FILE * file);
void bmp24_writePixelValue (bmp24 * image, int x, int y, FILE * file);
void bmp24_writePixelData (bmp24 * image, FILE * file);
bmp24 * bmp24_loadImage (const char * filename);
void bmp24_saveImage (bmp24 * image, const char * filename);
void bmp24_negative (bmp24 * image);
void bmp24_grayscale (bmp24 * image);
void bmp24_brightness (bmp24 * image, int value);
void bmp24_threshold(bmp24 *image, int threshold);
uint8_t equilibrage (int value);
pixel bmp24_convolution (bmp24 * image, int x, int y, float kernel[3][3], int kernelSize);
void bmp24_apply_filter (bmp24 * image, int kernel);
bmp24 * bmp24_copy_image(bmp24 * image, const char *name);
//Histogrammes 
void bmp24_equalize(bmp24 * image);
yuv ** bmp24_allocateDataYUV(int width, int height);


#endif