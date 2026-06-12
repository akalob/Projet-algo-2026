#include "image_24_bits.h"
#include "memoire.h"

pixel **bmp24_allocateDataPixels(int width, int height)
{
    pixel **p = malloc(height * sizeof(pixel *));
    if (p == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocate : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < height; i++)
    {
        p[i] = malloc(width * sizeof(pixel));
        if (p[i] == NULL)
        {
            fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocateDataPixels : %s\n", strerror(errno));
            for (int j = 0; j < i; j++)
            {
                free(p[j]);
            }
            free(p);
            sortir(1);
        }
    }
    modifier_list(p, data_pixel, height, NULL);
    return p;
}

void bmp24_freeDataPixels(pixel **pixels, int height)
{
    if (pixels == NULL)
    {
        sortir(1);
    }
    for (int i = 0; i < height; i++)
    {
        free(pixels[i]);
        pixels[i] = NULL;
    }
    free(pixels);
    pixels = NULL;
}

bmp24 *bmp24_allocate(int width, int height, int colorDepth)
{
    bmp24 *image = malloc(sizeof(bmp24));
    if (image == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocate : %s\n", strerror(errno));
        sortir(1);
    }
    image->data = bmp24_allocateDataPixels(width, height);
    image->width = width;
    image->height = height;
    image->colorDepth = colorDepth;
    return image;
}

void bmp24_free(bmp24 *image)
{
    if (image == NULL)
    {
        return;
    }
    bmp24_freeDataPixels(image->data, image->height);
    image->data = NULL;
    free(image);
    image = NULL;
}

void file_rawRead(uint32_t position, void *buffer, uint32_t size, size_t n, FILE *file)
{
    if (fseek(file, position, SEEK_SET) != 0)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de fseek dans file_rawRead\n");
        fclose(file);
        sortir(1);
    }
    size_t a = fread(buffer, size, n, file);
    if (a < n)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de lecture dans file_rawRead : %s\n", strerror(errno));
        fclose(file);
        sortir(1);
    }
}

void file_rawWrite(uint32_t position, void *buffer, uint32_t size, size_t n, FILE *file)
{
    if (fseek(file, position, SEEK_SET) != 0)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de fseek dans file_rawWrite\n");
        fclose(file);
        sortir(1);
    }
    size_t a = fwrite(buffer, size, n, file);
    if (a < n)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de lecture dans file_rawWrite : %s\n", strerror(errno));
        fclose(file);
        sortir(1);
    }
}

void bmp24_readPixelValue(bmp24 *image, int x, int y, FILE *file)
{
    int position = image->header.offset + (image->width * (image->height - y - 1) + x) * 3;
    uint8_t a[3];
    file_rawRead(position, a, sizeof(a), 1, file);
    image->data[y][x].blue = a[0];
    image->data[y][x].green = a[1];
    image->data[y][x].red = a[2];
}

void bmp24_readPixelData(bmp24 *image, FILE *file)
{
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            bmp24_readPixelValue(image, j, i, file);
        }
    }
}

void bmp24_writePixelValue(bmp24 *image, int x, int y, FILE *file)
{
    int position = image->header.offset + (image->width * (image->height - y - 1) + x) * 3;
    uint8_t a[3];
    a[0] = image->data[y][x].blue;
    a[1] = image->data[y][x].green;
    a[2] = image->data[y][x].red;
    file_rawWrite(position, a, sizeof(a), 1, file);
}

void bmp24_writePixelData(bmp24 *image, FILE *file)
{
    for (int i = image->height - 1; i >= 0; i--)
    {
        for (int j = 0; j < image->width; j++)
        {
            bmp24_writePixelValue(image, j, i, file);
        }
    }
}

bmp24 *bmp24_loadImage(const char *filename)
{
    if (filename == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : le nom du fichier est NULL dans bmp24_loadImage : %s\n", strerror(errno));
        sortir(1);
    }
    FILE *fichier_1 = fopen(filename, "rb");
    if (fichier_1 == NULL)
    {
        fprintf(stderr, "Erreur lors de l'ouverture de l'image dans bmp24_loadImage : %s\n", strerror(errno));
        sortir(1);
    }
    bmp24 image_1;
    file_rawRead(BITMAP_WIDTH, &image_1.width, sizeof(image_1.width), 1, fichier_1);
    file_rawRead(BITMAP_HEIGHT, &image_1.height, sizeof(image_1.height), 1, fichier_1);
    file_rawRead(BITMAP_DEPTH, &image_1.colorDepth, sizeof(image_1.colorDepth), 1, fichier_1);
    bmp24 *image = bmp24_allocate(image_1.width, image_1.height, image_1.colorDepth);
    modifier_list(image, bmp_24, 0, filename);
    file_rawRead(BITMAP_MAGIC, &image->header, HEADER_SIZE, 1, fichier_1);
    file_rawRead(BITMAP_INFO, &image->header_info, INFO_SIZE, 1, fichier_1);
    bmp24_readPixelData(image, fichier_1);
    fclose(fichier_1);
    return image;
}

void bmp24_saveImage(bmp24 *image, const char *filename)
{
    if (image == NULL || filename == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : les arguments sont NULL dans bmp24_saveImage : %s\n", strerror(errno));
        sortir(1);
    }
    FILE *fichier_1 = fopen(filename, "wb");
    if (fichier_1 == NULL)
    {
        fprintf(stderr, "Erreur lors de l'ouverture du fichier dans bmp24_saveImage : %s\n", strerror(errno));
        sortir(1);
    }
    file_rawWrite(BITMAP_MAGIC, &image->header, HEADER_SIZE, 1, fichier_1);
    file_rawWrite(BITMAP_INFO, &image->header_info, INFO_SIZE, 1, fichier_1);
    bmp24_writePixelData(image, fichier_1);
    fclose(fichier_1);
}

void bmp24_negative(bmp24 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp24_negative : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            image->data[i][j].blue = 255 - image->data[i][j].blue;
            image->data[i][j].green = 255 - image->data[i][j].green;
            image->data[i][j].red = 255 - image->data[i][j].red;
        }
    }
}

void bmp24_grayscale(bmp24 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur le nom de l'image est NULL dans bmp24_grayscale : %s\n", strerror(errno));
        sortir(1);
    }
    uint8_t moyenne;
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            moyenne = (image->data[i][j].blue + image->data[i][j].green + image->data[i][j].red) / 3;
            image->data[i][j].blue = image->data[i][j].green = image->data[i][j].red = moyenne;
        }
    }
}

uint8_t equilibrage(int value)
{
    if (value > 255)
    {
        return 255;
    }
    else if (value < 0)
    {
        return 0;
    }
    return (uint8_t)value;
}

void bmp24_brightness(bmp24 *image, int value)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp24_brightness : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            image->data[i][j].blue = equilibrage(image->data[i][j].blue + value);
            image->data[i][j].green = equilibrage(image->data[i][j].green + value);
            image->data[i][j].red = equilibrage(image->data[i][j].red + value);
        }
    }
}

void bmp24_threshold(bmp24 *image, int threshold)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp24_threshold : %s\n", strerror(errno));
        sortir(1);
    }
    float moyenne;
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            moyenne = (image->data[i][j].blue + image->data[i][j].green + image->data[i][j].red) / 3;
            if (moyenne >= threshold)
            {
                image->data[i][j].blue = 255;
                image->data[i][j].red = 255;
                image->data[i][j].green = 255;
            }
            else
            {
                image->data[i][j].blue = 0;
                image->data[i][j].red = 0;
                image->data[i][j].green = 0;
            }
        }
    }
}

pixel bmp24_convolution(bmp24 *image, int x, int y, float kernel[3][3], int kernelSize)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp24_convolution : %s\n", strerror(errno));
        sortir(1);
    }
    int n = kernelSize / 2;
    if (x + n >= image->width || x - n < 0 || y + n >= image->height || y - n < 0)
    {
        return image->data[y][x];
    }
    float valeur_b = 0;
    float valeur_g = 0;
    float valeur_r = 0;
    for (int i = -n; i <= n; i++)
    {
        for (int j = -n; j <= n; j++)
        {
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

void bmp24_apply_filter(bmp24 *image, int kernel)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp24_apply_filter : %s\n", strerror(errno));
        sortir(1);
    }
    int kernel_size = 3;
    float k_box[3][3] = {
        {1.f / 9, 1.f / 9, 1.f / 9}, {1.f / 9, 1.f / 9, 1.f / 9}, {1.f / 9, 1.f / 9, 1.f / 9}};
    float k_gauss[3][3] = {
        {1.f / 16, 2.f / 16, 1.f / 16}, {2.f / 16, 4.f / 16, 2.f / 16}, {1.f / 16, 2.f / 16, 1.f / 16}};
    float k_outline[3][3] = {
        {-1.f, -1.f, -1.f}, {-1.f, 8.f, -1.f}, {-1.f, -1.f, -1.f}};
    float k_emboss[3][3] = {
        {-2.f, -1.f, 0.f}, {-1.f, 1.f, 1.f}, {0.f, 1.f, 2.f}};
    float k_sharpen[3][3] = {
        {0.f, -1.f, 0.f}, {-1.f, 5.f, -1.f}, {0.f, -1.f, 0.f}};
    float (*a)[3] = NULL;
    if (kernel == boxBlur)
    {
        a = k_box;
    }
    else if (kernel == gaussianBlur)
    {
        a = k_gauss;
    }
    else if (kernel == outline)
    {
        a = k_outline;
    }
    else if (kernel == sharpen)
    {
        a = k_sharpen;
    }
    else if (kernel == emboss)
    {
        a = k_emboss;
    }
    else
    {
        errno = EIO;
        fprintf(stderr, "Erreur le kernel employé n'est pas valide dans bmp24_apply_filter : %s\n", strerror(errno));
        sortir(1);
    }

    pixel **temp = bmp24_allocateDataPixels(image->width, image->height);
    if (temp == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de temp dans bmp24_apply_filter\n");
        sortir(1);
    }
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            temp[i][j] = bmp24_convolution(image, j, i, a, kernel_size);
        }
    }
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            image->data[i][j] = temp[i][j];
        }
    }
    bmp24_freeDataPixels(temp, image->height);
}

bmp24 *bmp24_copy_image(bmp24 *image, const char *name)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est nul dans bmp24_copy_image : %s\n", strerror(errno));
        sortir(1);
    }
    bmp24 *copie = bmp24_allocate(image->width, image->height, image->colorDepth);
    copie->header = image->header;
    copie->header_info = image->header_info;
    for (int i = 0; i < copie->height; i++)
    {
        memcpy(copie->data[i], image->data[i], image->width * sizeof(pixel));
    }
    modifier_list(copie, bmp_24, 0, name);
    return copie;
}

yuv **bmp24_allocateDataYUV(int width, int height)
{
    yuv **p = malloc(height * sizeof(yuv *));
    if (p == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocateDataYUV : %s\n", strerror(errno));
        sortir(1);
    }
    for (int i = 0; i < height; i++)
    {
        p[i] = malloc(width * sizeof(yuv));
        if (p[i] == NULL)
        {
            fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_allocateDataPixels : %s\n", strerror(errno));
            for (int j = 0; j < i; j++)
            {
                free(p[j]);
            }
            free(p);
            sortir(1);
        }
    }
    modifier_list(p, data_YUV, height, NULL);
    return p;
}

void bmp24_equalize(bmp24 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp24_equalize : %s\n", strerror(errno));
        sortir(1);
    }
    yuv **t = bmp24_allocateDataYUV(image->width, image->height);
    unsigned int *hist = calloc(256, sizeof(unsigned int));
    if (hist == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de mémoire dans bmp24_equalize : %s\n", strerror(errno));
        sortir(1);
    }
    modifier_list(hist, simple, 0, NULL);
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            t[i][j].y = 0.299 * image->data[i][j].red + 0.587 * image->data[i][j].green + 0.114 * image->data[i][j].blue;
            t[i][j].u = -0.14713 * image->data[i][j].red - 0.28886 * image->data[i][j].green + 0.436 * image->data[i][j].blue;
            t[i][j].v = 0.615 * image->data[i][j].red - 0.51499 * image->data[i][j].green - 0.10001 * image->data[i][j].blue;
            hist[(int)t[i][j].y]++;
        }
    }
    unsigned int *cdf = bmp8_computeCDF(hist);
    actualiser(hist);
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            t[i][j].y = cdf[(int)t[i][j].y];
        }
    }
    actualiser(cdf);
    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            image->data[i][j].red = equilibrage(t[i][j].y + 1.13983 * t[i][j].v);
            image->data[i][j].green = equilibrage(t[i][j].y - 0.39465 * t[i][j].u - 0.58060 * t[i][j].v);
            image->data[i][j].blue = equilibrage(t[i][j].y + 2.03211 * t[i][j].u);
        }
    }
    actualiser(t);
}
