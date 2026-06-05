#include "image_24_bits.h"
#include "memoire.h"

pixel ** bmp24_allocateDataPixels (int width, int height){
    pixel ** p = malloc(height * sizeof(pixel *));
    if (p == NULL){
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocate : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < height; i++){
        p[i] = malloc(width * sizeof(pixel));
        if (p[i] == NULL){
            fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocateDataPixels : %s\n", strerror(errno));
            for (int j = 0; j < i; j++){
                free(p[j]);
            }
            free(p);
            sortir(1);
        }
    }
    return p;
}

void bmp24_freeDataPixels (pixel ** pixels, int height){
    if (pixels == NULL){
        sortir(1);
    }
    for (int i = 0; i < height; i++){
        free(pixels[i]);
    }
    free(pixels);
}

bmp24 * bmp24_allocate (int width, int height, int colorDepth){
    bmp24 * image = malloc(sizeof(bmp24));
    if (image == NULL){
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocate : %s\n", strerror(errno));
        sortir(1);
    }
    modifier_list(image, bmp_24);
    image->data = bmp24_allocateDataPixels(width, height);
    image->width = width;
    image->height = height;
    image->colorDepth = colorDepth;
    return image;
}

void bmp24_free (bmp24 * image){
    if (image == NULL){
        return;
    }
    bmp24_freeDataPixels(image->data, image->height);
    image->data = NULL;
    free(image);
    image = NULL;
}

void file_rawRead (uint32_t position, void * buffer, uint32_t size, size_t n, FILE * file) {
if (fseek(file, position, SEEK_SET) != 0) {
        errno = EIO;
        fprintf(stderr, "Erreur de fseek dans file_rawRead\n");
        fclose(file);
        sortir(1);
    }
size_t a = fread(buffer, size, n, file);
if (a < n){
    errno = EIO;
    fprintf(stderr, "Erreur de lecture dans file_rawRead : %s\n", strerror(errno));
    fclose(file);
    sortir(1);
}
}

void file_rawWrite (uint32_t position, void * buffer, uint32_t size, size_t n, FILE * file) {
if (fseek(file, position, SEEK_SET) != 0) {
        errno = EIO;
        fprintf(stderr, "Erreur de fseek dans file_rawWrite\n");
        fclose(file);
        sortir(1);
    }
size_t a = fwrite(buffer, size, n, file);
if (a < n){
    errno = EIO;
    fprintf(stderr, "Erreur de lecture dans file_rawWrite : %s\n", strerror(errno));
    fclose(file);
    sortir(1);
}
}

void bmp24_readPixelValue (bmp24 * image, int x, int y, FILE * file){
    int position = image->header.offset + (image->width * (image->height - y - 1) + x) * 3;
    uint8_t a[3];
    file_rawRead(position, a, sizeof(a), 1, file);
    image->data[y][x].blue = a[0];
    image->data[y][x].green = a[1];
    image->data[y][x].red = a [2];
}

void bmp24_readPixelData (bmp24 * image, FILE * file){
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            bmp24_readPixelValue (image, j, i, file);
        }
    }
}

void bmp24_writePixelValue (bmp24 * image, int x, int y, FILE * file){
    int position = image->header.offset + (image->width * (image->height - y - 1) + x) * 3;
    uint8_t a[3];
    a[0] = image->data[y][x].blue;
    a[1] = image->data[y][x].green;
    a[2] = image->data[y][x].red;
    file_rawWrite(position, a, sizeof(a), 1, file);
}

void bmp24_writePixelData (bmp24 * image, FILE * file){
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            bmp24_writePixelValue (image, j, i, file);
        }
    }
}


