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
    for (int i = image->height - 1; i >= 0; i--){
        for (int j = 0; j < image->width; j++){
            bmp24_writePixelValue(image, j, i, file);
        }
    }
}

bmp24 * bmp24_loadImage (const char * filename){
    if (filename == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur : le nom du fichier est NULL dans bmp24_loadImage : %s\n", strerror(errno));
        sortir(1);
    }
    FILE * fichier_1 = fopen(filename, "rb");
    if (fichier_1 == NULL){
        fprintf(stderr, "Erreur lors de l'ouverture de l'image dans bmp24_loadImage : %s\n", strerror(errno));
        sortir(1);
    }
    bmp24 image_1;
    file_rawRead(BITMAP_WIDTH, &image_1.width, sizeof(image_1.width), 1, fichier_1);
    file_rawRead(BITMAP_HEIGHT, &image_1.height, sizeof(image_1.height), 1, fichier_1);
    file_rawRead(BITMAP_DEPTH, &image_1.colorDepth, sizeof(image_1.colorDepth), 1, fichier_1);
    bmp24 * image = bmp24_allocate(image_1.width, image_1.height, image_1.colorDepth);
    file_rawRead(BITMAP_MAGIC, &image->header, HEADER_SIZE, 1, fichier_1);
    file_rawRead(BITMAP_INFO, &image->header_info, INFO_SIZE, 1, fichier_1);
    bmp24_readPixelData(image, fichier_1);
    fclose(fichier_1);
    return image;
}

void bmp24_saveImage (bmp24 * image, const char * filename){
    if (image == NULL || filename == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur : les arguments sont NULL dans bmp24_saveImage : %s\n", strerror(errno));
        sortir(1);
    }
    FILE * fichier_1 = fopen(filename, "wb");
    if (fichier_1 == NULL){
        fprintf(stderr, "Erreur lors de l'ouverture du fichier dans bmp24_saveImage : %s\n", strerror(errno));
        sortir(1);
    }
    file_rawWrite(BITMAP_MAGIC, &image->header, HEADER_SIZE, 1, fichier_1);
    file_rawWrite(BITMAP_INFO, &image->header_info, INFO_SIZE, 1, fichier_1);
    bmp24_writePixelData(image, fichier_1);
    fclose(fichier_1);
}

void bmp24_negative (bmp24 * image){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp24_negative : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            image->data[i][j].blue = 255 - image->data[i][j].blue;
            image->data[i][j].green = 255 - image->data[i][j].green;
            image->data[i][j].red = 255 - image->data[i][j].red;
        } 
    }
}

void bmp24_grayscale (bmp24 * image){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur le nom de l'image est NULL dans bmp24_grayscale : %s\n", strerror(errno));
        sortir(1);
    }
    uint8_t moyenne;
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            moyenne = (image->data[i][j].blue + image->data[i][j].green + image->data[i][j].red) /3;
            image->data[i][j].blue = image->data[i][j].green = image->data[i][j].red = moyenne;
        } 
    }
}

uint8_t equilibrage (int value){
    if (value > 255){
        return 255;
    }
    else if (value < 0){
        return 0;
    }
    return (uint8_t)value;
}

void bmp24_brightness (bmp24 * image, int value){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp24_brightness : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            image->data[i][j].blue = equilibrage(image->data[i][j].blue + value);
            image->data[i][j].green = equilibrage(image->data[i][j].green + value);
            image->data[i][j].red = equilibrage(image->data[i][j].red + value);
        } 
    }
}

pixel bmp24_convolution (bmp24 * image, int x, int y, float ** kernel, int kernelSize){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp24_convolution : %s\n", strerror(errno));
        sortir(1);
    }
    int n = kernelSize/2;
    if (x + n > image->width || x - n < 0 || y + n > image->height || y - n < 0){
        return image->data[y][x];
    }
    float valeur_b = 0;
    float valeur_g = 0;
    float valeur_r = 0;
    for (int i = -n; i <= n; i++){
        for (int j = -n; j <= n; j++){
            valeur_b += image->data[i + y][j + x].blue * kernel[i + n][j + n];
            valeur_g += image->data[i + y][j + x].green * kernel[i + n][j + n];
            valeur_r += image->data[i + y][j + x].red * kernel[i + n][j + n];
        }   
    }
    pixel a;
    a.blue = equilibrage(valeur_b);
    a.green = equilibrage(valeur_g);
    a.red = equilibrage(valeur_r);
    return a;
}

void bmp24_apply_filter (bmp24 * image, int kernel){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp24_apply_filter : %s\n", strerror(errno));
        sortir(1);
    }
    int kernel_size = 3;
    // Box Blur
    float box_l0[] = {1.f/9, 1.f/9, 1.f/9}; float box_l1[] = {1.f/9, 1.f/9, 1.f/9}; float box_l2[] = {1.f/9, 1.f/9, 1.f/9};
    float *k_box[] = {box_l0, box_l1, box_l2};
    // Gaussian Blur
    float g_l0[] = {1.f/16, 2.f/16, 1.f/16}; float g_l1[] = {2.f/16, 4.f/16, 2.f/16}; float g_l2[] = {1.f/16, 2.f/16, 1.f/16};
    float *k_gauss[] = {g_l0, g_l1, g_l2};
    // Outline
    float o_l0[] = {-1.f, -1.f, -1.f}; float o_l1[] = {-1.f,  8.f, -1.f}; float o_l2[] = {-1.f, -1.f, -1.f};
    float *k_outline[] = {o_l0, o_l1, o_l2};
    // Emboss
    float e_l0[] = {-2.f, -1.f,  0.f}; float e_l1[] = {-1.f,  1.f,  1.f}; float e_l2[] = { 0.f,  1.f,  2.f};
    float *k_emboss[] = {e_l0, e_l1, e_l2};
    // Sharpen
    float s_l0[] = { 0.f, -1.f,  0.f}; float s_l1[] = {-1.f,  5.f, -1.f}; float s_l2[] = { 0.f, -1.f,  0.f};
    float *k_sharpen[] = {s_l0, s_l1, s_l2};
    //
    float ** a = NULL;
    if (kernel == boxBlur){
        a = k_box;
    }
    else if (kernel == gaussianBlur){
        a = k_gauss;
    }
    else if (kernel == outline){
        a = k_outline;
    }
    else if (kernel == sharpen){
        a= k_sharpen;
    }
    else if (kernel == emboss){
        a = k_emboss;
    }
    else {
    errno = EIO;
    fprintf(stderr, "Erreur le kernel employé n'est pas valide dans bmp24_apply_filter : %s\n", strerror(errno));
    sortir(1);
    }
    pixel ** temp = bmp24_allocateDataPixels(image->width, image->height);
    for(int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            temp[i][j] = bmp24_convolution(image, j, i, a, kernel_size);
        }
    }
    for (int i = 0; i < image->height; i++){
        for (int j = 0; j < image->width; j++){
            image->data[i][j] = temp[i][j];
        }
    }
    actualiser(temp);
}

bmp24 * bmp24_copy_image(bmp24 * image){
    if (image == NULL){
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est nul dans bmp24_copy_image : %s\n", strerror(errno));
        sortir(1);
    }
    bmp24 * copie = bmp24_allocate(image->width, image->height, image->colorDepth);
    copie->header = image->header;
    copie->header_info = image->header_info;
    for (int i = 0; i < copie->height; i++){
        memcpy(copie->data[i], image->data[i], image->width * sizeof(pixel));
    }
    return copie;
}

void bmp24_printInfo(const bmp24 * image, const char * nom_variable) {
    if (image == NULL) {
        printf("\n========================================\n");
        printf("  DÉBOGAGE : %s est NULL !\n", nom_variable);
        printf("========================================\n");
        return;
    }

    printf("\n========================================\n");
    printf("  LOGS STRUCTURE BMP24 : %s\n", nom_variable);
    printf("========================================\n");
    
    printf("--- VARIABLES STRUCTURE GENERALE ---\n");
    printf("  - Adresse en mémoire : %p\n", (void*)image);
    printf("  - Largeur (width)    : %d pixels\n", image->width);
    printf("  - Hauteur (height)   : %d pixels\n", image->height);
    printf("  - Profondeur (depth) : %d bits\n", image->colorDepth);
    printf("  - Pointeur de données: %p\n", (void*)image->data);
    if (image->data != NULL) {
        printf("    * Ligne 0 (data[0]): %p\n", (void*)image->data[0]);
    }

    printf("\n--- BMP HEADER (14 octets) ---\n");
    printf("  - type      (Magic Nb) : 0x%04X (Attendu: 0x4D42 pour 'BM')\n", image->header.type);
    printf("  - size      (Fichier)  : %u octets\n", image->header.size);
    printf("  - reserved1            : %u\n", image->header.reserved1);
    printf("  - reserved2            : %u\n", image->header.reserved2);
    printf("  - offset    (Data start): %u octets (Attendu: 54)\n", image->header.offset);

    printf("\n--- BMP INFO HEADER (40 octets) ---\n");
    printf("  - size      (Header)   : %u octets (Attendu: 40)\n", image->header_info.size);
    printf("  - width     (Largeur)  : %d pixels\n", image->header_info.width);
    printf("  - height    (Hauteur)  : %d pixels\n", image->header_info.height);
    printf("  - planes               : %u (Attendu: 1)\n", image->header_info.planes);
    printf("  - bits      (Prof. BMP): %u bits (Attendu: 24)\n", image->header_info.bits);
    printf("  - compression          : %u (Attendu: 0 pour aucun)\n", image->header_info.compression);
    printf("  - imagesize            : %u octets\n", image->header_info.imagesize);
    printf("  - xresolution          : %d\n", image->header_info.xresolution);
    printf("  - yresolution          : %d\n", image->header_info.yresolution);
    printf("  - ncolors              : %u\n", image->header_info.ncolors);
    printf("  - importantcolors      : %u\n", image->header_info.importantcolors);
    printf("========================================\n\n");
}
