#include "image_8_bits.h"
#include "memoire.h"

bmp8 *bmp8_load_image(const char *filename)
{
    if (filename == NULL)
    {
        errno = EINVAL; // EINVAL signifie que l'argument est invalide, mais dans ce cas, on peut l'utiliser pour dire que le nom du fichier est NULL
        fprintf(stderr, "Erreur : le nom du fichier est NULL dans bmp8_load_image: %s\n", strerror(errno));
        sortir(1);
    }
    FILE *fichier_1 = fopen(filename, "rb");
    if (fichier_1 == NULL)
    {
        // errno est automatiquement modifie
        fprintf(stderr, "Erreur d'ouverture du fichier dans bmp8_load_image: %s\n", strerror(errno));
        sortir(1); // si le fichier n'a pas pu etre ouvert, on retourne une erreur
    }
    bmp8 *image = malloc(sizeof(bmp8));
    if (image == NULL)
    {
        // errno est automatiquement modifie
        fprintf(stderr, "Erreur d'allocation de la memoire de la structure dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la memoire n'a pas pu etre allouee, on retourne une erreur
    }
    modifier_list(image, bmp_8, 0, filename);
    size_t nbr_lu_header = fread(&(image->header), sizeof(image->header), 1, fichier_1); //
    if (nbr_lu_header < 1)
    {
        errno = EIO; // EIO signifie que l'entree/sortie a echoue, mais dans ce cas, on peut l'utiliser pour dire que la lecture de l'en tete a echoue
        fprintf(stderr, "Erreur de lecture de l'en-tete dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la lecture de l'en tete a echoue, on retourne une erreur
    }
    if (image->header[0] != 'B' || image->header[1] != 'M')
    {
        errno = ENOEXEC; // ENOEXCEC signifie que le fichier n'est pas executable, mais dans ce cas, on peut l'utiliser pour dire que le fichier n'est pas une image bmp
        fprintf(stderr, "Le fichier n'est pas une image BMP dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si le fichier n'est pas une image bmp, on retourne une erreur
    }
    image->color_depth = ((uint16_t)image->header[28]) |
                         ((uint16_t)image->header[29] << 8);
    if (image->color_depth != 8)
    {
        errno = ENOEXEC;
        fprintf(stderr, "Le fichier n'est pas une image BMP 8 bits dans bmp8_load_image : %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la profondeur de couleur n'est pas de 8 bits, on retourne une erreur
    }
    image->width =
        ((uint32_t)image->header[18]) |
        ((uint32_t)image->header[19] << 8) |
        ((uint32_t)image->header[20] << 16) |
        ((uint32_t)image->header[21] << 24);

    image->height =
        ((uint32_t)image->header[22]) |
        ((uint32_t)image->header[23] << 8) |
        ((uint32_t)image->header[24] << 16) |
        ((uint32_t)image->header[25] << 24);

    image->data_size =
        ((uint32_t)image->header[34]) |
        ((uint32_t)image->header[35] << 8) |
        ((uint32_t)image->header[36] << 16) |
        ((uint32_t)image->header[37] << 24);

    if (image->data_size == 0)
    {
        // En 8 bits, chaque ligne doit etre un multiple de 4 octets (padding)
        uint32_t taille_ligne_avec_padding = ((image->width + 3) / 4) * 4;
        image->data_size = taille_ligne_avec_padding * image->height;
    } // fonction recuperer car dans la data les valeurs etaient mises a 0

    size_t nbr_lu_couleur = fread(&(image->color_table), sizeof(image->color_table), 1, fichier_1);
    if (nbr_lu_couleur < 1)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de lecture de la table de couleur dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la lecture de la table de couleur a echoue, on retourne une erreur
    }

    image->data = malloc(image->data_size);
    if (image->data == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de la memoire pour la data dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la memoire pour les donnees de l'image n'a pas pu etre allouee, on retourne une erreur
    }

    size_t nbr_lu_data = fread(image->data, image->data_size, 1, fichier_1);
    if (nbr_lu_data < 1)
    {
        errno = EIO;
        fprintf(stderr, "Erreur de lecture de la data dans bmp8_load_image: %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si la lecture des donnees de l'image a echoue, on retourne une erreur
    }
    fclose(fichier_1);
    return image;
}

void bmp8_save_image(const char *filename, bmp8 *image)
{
    if (filename == NULL || image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : le nom du fichier ou l'image est NULL dans bmp8_save_image : %s\n", strerror(errno));
        sortir(1);
    }
    FILE *fichier_1 = fopen(filename, "wb");
    if (fichier_1 == NULL)
    {
        fprintf(stderr, "Erreur d'ouverture du fichier dans bmp8_save_image : %s\n", strerror(errno));
        sortir(1); // si le fichier n'a pas pu etre ouvert, on retourne une erreur
    }
    size_t nbr_w_header = fwrite(&(image->header), sizeof(image->header), 1, fichier_1);
    if (nbr_w_header < 1)
    {
        errno = EIO;
        fprintf(stderr, "Erreur d'ecriture de l'en-tete dans bmp8_save_image : %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si l'ecriture de l'en tete a echoue, on retourne une erreur
    }
    size_t nbr_w_couleur = fwrite(&(image->color_table), sizeof(image->color_table), 1, fichier_1);
    if (nbr_w_couleur < 1)
    {
        fclose(fichier_1);
        errno = EIO;
        fprintf(stderr, "Erreur d'ecriture de la table de couleur dans bmp8_save_image : %s\n", strerror(errno));
        sortir(1); // si l'ecriture de la table de couleur a echoue, on retourne une erreur
    }
    size_t nbr_w_data = fwrite((image->data), image->data_size, 1, fichier_1);
    if (nbr_w_data < 1)
    {
        errno = EIO;
        fprintf(stderr, "Erreur d'ecriture de la taille de la data dans bmp8_save_image : %s\n", strerror(errno));
        fclose(fichier_1);
        sortir(1); // si l'ecriture des donnees de l'image a echoue, on retourne une erreur
    }
    fclose(fichier_1);
}

bmp8 *bmp8_copy_image(bmp8 *image, const char *name)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_copy_image : %s\n", strerror(errno));
        sortir(1);
    }
    bmp8 *copy = malloc(sizeof(bmp8));
    if (copy == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de memoire dans bmp8_copy_image : %s\n", strerror(errno));
        sortir(1);
    }
    *copy = *image;
    copy->data = malloc(copy->data_size);
    if (copy->data == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de memoire de la data dans bmp8_copy_image : %s\n", strerror(errno));
        sortir(1);
    }
    memcpy(copy->data, image->data, copy->data_size);
    modifier_list(copy, bmp_8, 0, name);
    return copy;
}

void bmp8_free_image(bmp8 *image)
{
    if (image == NULL)
    {
        return;
    }
    free(image->data);
    image->data = NULL;
    free(image);
    image = NULL;
}

void bmp8_print_info(bmp8 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_print_info : %s\n", strerror(errno));
        sortir(1);
    }
    fprintf(stdout, "Image Info :\n");
    fprintf(stdout, "\tWidth : %u\n", image->width);
    fprintf(stdout, "\tHeight : %u\n", image->height);
    fprintf(stdout, "\tColor Depth : %u\n", image->color_depth);
    fprintf(stdout, "\tData Size : %u\n", image->data_size);
}

void bmp8_negative(bmp8 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_negative : %s\n", strerror(errno));
        sortir(1);
    }
    for (unsigned int i = 0; i < image->data_size; i++)
    {
        image->data[i] = 255 - image->data[i];
    }
}

void bmp8_brightness(bmp8 *image, int value)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_brightness : %s\n", strerror(errno));
        sortir(1);
    }
    int temp;
    for (unsigned int i = 0; i < image->data_size; i++)
    {
        temp = (int)image->data[i] + value;
        if (temp > 255)
        {
            image->data[i] = 255;
        }
        else if (temp < 0)
        {
            image->data[i] = 0;
        }
        else
        {
            image->data[i] = (unsigned char)temp;
        }
    }
}

void bmp8_threshold(bmp8 *image, int threshold)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_threshold : %s\n", strerror(errno));
        sortir(1);
    }
    for (unsigned int i = 0; i < image->data_size; i++)
    {
        if (image->data[i] >= threshold)
        {
            image->data[i] = 255;
        }
        else
        {
            image->data[i] = 0;
        }
    }
}

void bmp8_applyFilter(bmp8 *image, float kernel[3][3], int kernelSize)
{
    fprintf(stdout, "VERSION DEBUG\n");
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur : l'image est NULL dans bmp8_applyFilter : %s\n", strerror(errno));
        sortir(1);
    }
    unsigned char *temp = NULL;
    int n = kernelSize / 2;
    float valeur = 0;
    temp = malloc(image->data_size * sizeof(unsigned char));
    if (temp == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de memoire dans bmp_8_applyFilter : %s\n", strerror(errno));
        sortir(1);
    }
    modifier_list(temp, simple, 0, NULL);
    for (int i = n; i < image->height - n; i++)
    {
        for (int j = n; j < image->width - n; j++)
        {
            for (int k = -n; k <= n; k++)
            {
                for (int l = -n; l <= n; l++)
                {
                    valeur += image->data[((i + k) * image->width + (j + l))] * kernel[k + n][l + n];
                }
            }
            if (valeur < 0)
            {
                valeur = 0;
            }
            else if (valeur > 255)
            {
                valeur = 255;
            }
            temp[i * image->width + j] = valeur;
            valeur = 0;
        }
    }
    for (int i = n; i < image->height - n; i++)
    {
        for (int j = n; j < image->width - n; j++)
        {
            image->data[i * image->width + j] = temp[i * image->width + j];
        }
    }
    actualiser(temp);
}

void bmp8_changement_image(bmp8 *image, int kernel)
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
        fprintf(stderr, "Erreur le kernel employe n'est pas valide dans bmp8_changement_image : %s\n", strerror(errno));
        sortir(1);
    }
    bmp8_applyFilter(image, a, kernel_size);
}

unsigned int *bmp8_computeHistogram(bmp8 *image)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp8_computeHistogram : %s\n", strerror(errno));
        sortir(1);
    }
    unsigned int *t = calloc(256, sizeof(unsigned int));
    if (t == NULL)
    {
        fprintf(stderr, "Erreur d'allocation de memoire dans bmp8_computeHistogram : %s\n", strerror(errno));
        sortir(1);
    }
    modifier_list(t, simple, 0, NULL);
    for (unsigned int i = 0; i < image->data_size; i++)
    {
        t[image->data[i]]++;
    }
    return t;
}

unsigned int *bmp8_computeCDF(unsigned int *hist)
{
    if (hist == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur le pointeur est vide dans bmp8_computeCDF : %s\n", strerror(errno));
        sortir(1);
    }
    unsigned int *cdf = malloc(256 * sizeof(unsigned int));
    if (cdf == NULL)
    {
        fprintf(stderr, "Erreur lors de l'allocation de memoire dans bmp8_computeCDF : %s\n", strerror(errno));
        sortir(1);
    }
    modifier_list(cdf, simple, 0, NULL);
    int total = 0;
    for (int i = 0; i < 256; i++)
    {
        total += hist[i];
        cdf[i] = total;
    }
    int min = 0;
    while (cdf[min] == 0)
    {
        min++;
    }
    min = cdf[min];
    for (int i = 0; i < 256; i++)
    {
        cdf[i] = round((double)((cdf[i] - min) * 255) / (total - min));
    }
    return cdf;
}

void bmp8_equalize(bmp8 *image, unsigned int *hist_eq)
{
    if (image == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'image est NULL dans bmp8_equalize : %s\n", strerror(errno));
        sortir(1);
    }
    if (hist_eq == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur l'histogramme est NULL dans bmp8_equalize : %s\n", strerror(errno));
        sortir(1);
    }
    int temp;
    for (int i = 0; i < image->data_size; i++)
    {
        if (hist_eq[image->data[i]] > 255)
        {
            temp = 255;
        }
        else if (hist_eq[image->data[i]] < 0)
        {
            temp = 0;
        }
        else
        {
            temp = hist_eq[image->data[i]];
        }
        image->data[i] = temp;
    }
}

void bmp8_gestion_histo(bmp8 * image){
    unsigned int * hist = bmp8_computeHistogram(image);
    unsigned int * hist_eq = bmp8_computeCDF(hist);
    bmp8_equalize(image, hist_eq);
    actualiser(hist);
    actualiser(hist_eq);
}