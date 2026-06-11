#include "test.h"

void affichage_erreur_copieImage_bmp24(void)
{
    // 1. Chargement de l'originale
    bmp24 *imageOriginale = bmp24_loadImage("flowers_color.bmp");
    bmp24_printInfo(imageOriginale, "imageOriginale");

    // 2. Copie et modification
    bmp24 *imageCopie = bmp24_copy_image(imageOriginale, "imageCopie");
    bmp24_negative(imageCopie);
    bmp24_printInfo(imageCopie, "imageCopie");

    // 3. Sauvegarde
    printf("--- eCRITURE DU FICHIER ---\n");
    bmp24_saveImage(imageCopie, "copie_negative_flowers.bmp");
}

void test_ensemble_des_fonctions_bmp8(void)
{
    const char *image_entree = "barbara_gray.bmp";

    printf("==================================================\n");
    printf("    TESTS VISUELS ET SAUVEGARDES AUTOMATIQUES     \n");
    printf("==================================================\n\n");

    // 1. Chargement de la source
    printf("[MOTEUR] Chargement de la source %s...\n", image_entree);
    bmp8 *img_origine = bmp8_load_image(image_entree);

    if (img_origine == NULL)
    {
        fprintf(stderr, "Impossible de charger l'image de test.\n");
        sortir(1);
    }
    printf(" Image source prete.\n\n");

    // --- TRANSFORMATION 1 : NeGATIF ---
    printf("[LOG] Application : Negatif...\n");
    bmp8 *img_neg = bmp8_copy_image(img_origine, "01_test_8bit_negative.bmp");
    if (img_neg != NULL)
    {
        bmp8_negative(img_neg);
        bmp8_save_image("01_test_8bit_negative.bmp", img_neg);
        printf("       ->  Sauvegarde : 01_test_8bit_negative.bmp\n");
    }

    // --- TRANSFORMATION 2 : LUMINOSITe (Facile a valider) ---
    printf("\n[LOG] Application : Luminosite (+80)...\n");
    bmp8 *img_lum = bmp8_copy_image(img_origine, "02_test_8bit_brightness.bmp");
    if (img_lum != NULL)
    {
        bmp8_brightness(img_lum, 80); // +80 permet de voir directement si les blancs saturent proprement
        bmp8_save_image("02_test_8bit_brightness.bmp", img_lum);
        printf("       ->  Sauvegarde : 02_test_8bit_brightness.bmp\n");
    }

    // --- TRANSFORMATION 3 : SEUILLAGE (Le plus facile a checker) ---
    printf("\n[LOG] Application : Seuillage (Seuil strict a 128)...\n");
    bmp8 *img_seuil = bmp8_copy_image(img_origine, "03_test_8bit_threshold.bmp");
    if (img_seuil != NULL)
    {
        bmp8_threshold(img_seuil, 128); // Moitie noir / Moitie blanc
        bmp8_save_image("03_test_8bit_threshold.bmp", img_seuil);
        printf("       ->  Sauvegarde : 03_test_8bit_threshold.bmp\n");
    }

    // --- TRANSFORMATIONS CONVOLUTIONS (Filtres) ---
    printf("\n[LOG] Lancement de la suite des filtres de convolution...\n");

    struct
    {
        int id;
        const char *nom;
        const char *fichier_sortie;
    } filtres[] = {
        {boxBlur, "Box Blur", "04_test_8bit_filter_boxBlur.bmp"},
        {gaussianBlur, "Gaussian Blur", "05_test_8bit_filter_gaussianBlur.bmp"},
        {outline, "Outline", "06_test_8bit_filter_outline.bmp"},
        {emboss, "Emboss", "07_test_8bit_filter_emboss.bmp"},
        {sharpen, "Sharpen", "08_test_8bit_filter_sharpen.bmp"}};

    int nb_filtres = sizeof(filtres) / sizeof(filtres[0]);

    for (int i = 0; i < nb_filtres; i++)
    {
        bmp8 *img_filtree = bmp8_copy_image(img_origine, filtres[i].fichier_sortie);
        if (img_filtree == NULL)
            continue;

        bmp8_changement_image(img_filtree, filtres[i].id);
        bmp8_save_image(filtres[i].fichier_sortie, img_filtree);
        printf("       ->  Sauvegarde [%s] : %s\n", filtres[i].nom, filtres[i].fichier_sortie);
    }

    printf("\n==================================================\n");
    printf("   FIN. Tous les fichiers de controle sont prets !\n");
    printf("==================================================\n");
}
void bmp8_printInfo(const bmp8 *image, const char *nom_variable)
{
    if (image == NULL)
    {
        printf("\n========================================\n");
        printf("  DEBOGAGE : %s est NULL !\n", nom_variable);
        printf("========================================\n");
        return;
    }

    printf("\n========================================\n");
    printf("  LOGS STRUCTURE BMP8 : %s\n", nom_variable);
    printf("========================================\n");

    printf("--- VARIABLES STRUCTURE GENERALE ---\n");
    printf("  - Adresse en memoire : %p\n", (void *)image);
    printf("  - Largeur (width)    : %u pixels\n", image->width);
    printf("  - Hauteur (height)   : %u pixels\n", image->height);
    printf("  - Profondeur (depth) : %u bits\n", image->color_depth);
    printf("  - Taille des donnees : %u octets\n", image->data_size);
    printf("  - Pointeur de donnees: %p\n", (void *)image->data);

    printf("\n--- BMP HEADER (54 octets bruts) ---\n");
    uint16_t type;
    uint32_t size, offset;
    memcpy(&type, image->header + 0, 2);
    memcpy(&size, image->header + 2, 4);
    memcpy(&offset, image->header + 10, 4);
    printf("  - type   (Magic Nb)  : 0x%04X (Attendu: 0x4D42 pour 'BM')\n", type);
    printf("  - size   (Fichier)   : %u octets\n", size);
    printf("  - offset (Data start): %u octets (Attendu: 1078)\n", offset);

    printf("\n--- BMP INFO HEADER ---\n");
    uint32_t header_size, img_width, img_height, imagesize, compression;
    uint16_t planes, bits;
    memcpy(&header_size, image->header + 14, 4);
    memcpy(&img_width, image->header + 18, 4);
    memcpy(&img_height, image->header + 22, 4);
    memcpy(&planes, image->header + 26, 2);
    memcpy(&bits, image->header + 28, 2);
    memcpy(&compression, image->header + 30, 4);
    memcpy(&imagesize, image->header + 34, 4);
    printf("  - size        (Header)  : %u octets (Attendu: 40)\n", header_size);
    printf("  - width       (Largeur) : %u pixels\n", img_width);
    printf("  - height      (Hauteur) : %u pixels\n", img_height);
    printf("  - planes                : %u (Attendu: 1)\n", planes);
    printf("  - bits        (Prof.)   : %u bits (Attendu: 8)\n", bits);
    printf("  - compression           : %u (Attendu: 0)\n", compression);
    printf("  - imagesize             : %u octets\n", imagesize);

    printf("\n--- COLOR TABLE (1024 octets) ---\n");
    printf("  - Premiere entree [0] : B=%u G=%u R=%u reserved=%u\n",
           image->color_table[0], image->color_table[1],
           image->color_table[2], image->color_table[3]);
    printf("  - Derniere entree[255]: B=%u G=%u R=%u reserved=%u\n",
           image->color_table[1020], image->color_table[1021],
           image->color_table[1022], image->color_table[1023]);

    printf("\n--- DONNEES PIXELS ---\n");
    if (image->data != NULL)
    {
        printf("  - Premier pixel [0]  : %u\n", image->data[0]);
        printf("  - Pixel [width+1]    : %u\n", image->data[image->width + 1]);
        printf("  - Dernier pixel      : %u\n", image->data[image->data_size - 1]);
    }
    else
    {
        printf("  - data est NULL !\n");
    }
    printf("========================================\n\n");
}

void bmp24_printInfo(const bmp24 *image, const char *nom_variable)
{
    if (image == NULL)
    {
        printf("\n========================================\n");
        printf("  DeBOGAGE : %s est NULL !\n", nom_variable);
        printf("========================================\n");
        return;
    }

    printf("\n========================================\n");
    printf("  LOGS STRUCTURE BMP24 : %s\n", nom_variable);
    printf("========================================\n");

    printf("--- VARIABLES STRUCTURE GENERALE ---\n");
    printf("  - Adresse en memoire : %p\n", (void *)image);
    printf("  - Largeur (width)    : %d pixels\n", image->width);
    printf("  - Hauteur (height)   : %d pixels\n", image->height);
    printf("  - Profondeur (depth) : %d bits\n", image->colorDepth);
    printf("  - Pointeur de donnees: %p\n", (void *)image->data);
    if (image->data != NULL)
    {
        printf("    * Ligne 0 (data[0]): %p\n", (void *)image->data[0]);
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

void test_ensemble_fonction_bmp24(void)
{
    const char *image_entree = "flowers_color.bmp"; // Assure-toi de l'extension (.bmp)

    printf("\n==================================================\n");
    printf("    TESTS VISUELS AUTOMATIQUES - MODULE BMP 24    \n");
    printf("==================================================\n\n");

    // 1. Test du chargement (Utilise implicitement allocate, readPixelData, etc.)
    printf("[MOTEUR] Chargement de l'image source : %s...\n", image_entree);
    bmp24 *img_origine = bmp24_loadImage(image_entree);

    if (img_origine == NULL)
    {
        fprintf(stderr, "Erreur : Impossible de charger %s. Fin des tests BMP24.\n", image_entree);
        return;
    }
    printf(" Image source chargee avec succes (%dx%d).\n\n", img_origine->width, img_origine->height);

    // --- TEST 1 : NeGATIF ---
    printf("[LOG] Application : Negatif...\n");
    bmp24 *img_neg = bmp24_copy_image(img_origine, "01_test_24bit_negative.bmp");
    if (img_neg != NULL)
    {
        bmp24_negative(img_neg);
        bmp24_saveImage(img_neg, "01_test_24bit_negative.bmp");
        printf("       ->  Sauvegarde : 01_test_24bit_negative.bmp\n");
    }

    // --- TEST 2 : NIVEAUX DE GRIS (GRAYSCALE) ---
    printf("\n[LOG] Application : Grayscale (Niveaux de gris)...\n");
    bmp24 *img_gray = bmp24_copy_image(img_origine, "02_test_24bit_grayscale.bmp");
    if (img_gray != NULL)
    {
        bmp24_grayscale(img_gray);
        bmp24_saveImage(img_gray, "02_test_24bit_grayscale.bmp");
        printf("       ->  Sauvegarde : 02_test_24bit_grayscale.bmp\n");
    }

    // --- TEST 3 : LUMINOSITe (+80) ---
    printf("\n[LOG] Application : Luminosite (+80)...\n");
    bmp24 *img_lum = bmp24_copy_image(img_origine, "03_test_24bit_brightness.bmp");
    if (img_lum != NULL)
    {
        bmp24_brightness(img_lum, 80);
        bmp24_saveImage(img_lum, "03_test_24bit_brightness.bmp");
        printf("       ->  Sauvegarde : 03_test_24bit_brightness.bmp\n");
    }

    // --- TEST 4 : FILTRES DE CONVOLUTION ---
    printf("\n[LOG] Lancement des filtres de convolution (BMP24)...\n");

    // Tableau de structures pour automatiser le test des filtres
    struct
    {
        int id;
        const char *nom;
        const char *fichier_sortie;
    } filtres[] = {
        {boxBlur, "Box Blur", "04_test_24bit_filter_boxBlur.bmp"},
        {gaussianBlur, "Gaussian Blur", "05_test_24bit_filter_gaussianBlur.bmp"},
        {outline, "Outline", "06_test_24bit_filter_outline.bmp"},
        {emboss, "Emboss", "07_test_24bit_filter_emboss.bmp"},
        {sharpen, "Sharpen", "08_test_24bit_filter_sharpen.bmp"}};

    int nb_filtres = sizeof(filtres) / sizeof(filtres[0]);

    for (int i = 0; i < nb_filtres; i++)
    {
        printf("  -> Filtrage en cours : %s...\n", filtres[i].nom);

        bmp24 *img_filtree = bmp24_copy_image(img_origine, filtres[i].fichier_sortie);
        if (img_filtree == NULL)
            continue;

        // Appel de ta fonction globale de filtrage
        bmp24_apply_filter(img_filtree, filtres[i].id);

        // Sauvegarde du resultat
        bmp24_saveImage(img_filtree, filtres[i].fichier_sortie);
        printf("        Sauvegarde : %s\n", filtres[i].fichier_sortie);
    }

    printf("\n==================================================\n");
    printf("   FIN DES TESTS BMP24. Fichiers de controle prets !\n");
    printf("==================================================\n");
}

void print_histogram_info(bmp8 *image, const char *label)
{
    unsigned int *hist = bmp8_computeHistogram(image);
    if (hist == NULL)
        return;

    int min_val = -1;
    int max_val = -1;
    double moyenne = 0;
    int total = 0;

    for (int i = 0; i < 256; i++)
    {
        if (hist[i] > 0)
        {
            if (min_val == -1)
                min_val = i;
            max_val = i;
            moyenne += i * hist[i];
            total += hist[i];
        }
    }
    moyenne /= total;

    printf("[%s] min=%d | max=%d | moyenne=%.2f\n", label, min_val, max_val, moyenne);
    actualiser(hist);
}

void test_histogram_8bits(void)
{
    printf("=== Test histogramme 8 bits ===\n");

    bmp8 *image = bmp8_load_image("barbara_gray.bmp");
    if (image == NULL)
    {
        printf("Erreur chargement image\n");
        return;
    }
    print_histogram_info(image, "original");

    // --- Negative ---
    bmp8 *copie_neg = bmp8_copy_image(image, "01_negative.bmp");
    bmp8_negative(copie_neg);
    bmp8_save_image("01_negative.bmp", copie_neg);
    print_histogram_info(copie_neg, "negative");

    unsigned int *hist_neg = bmp8_computeHistogram(copie_neg);
    unsigned int *cdf_neg = bmp8_computeCDF(hist_neg);
    actualiser(hist_neg);
    bmp8_equalize(copie_neg, cdf_neg);
    actualiser(cdf_neg);
    bmp8_save_image("02_negative_equalized.bmp", copie_neg);
    print_histogram_info(copie_neg, "negative equalized");
    actualiser(copie_neg);

    // --- Brightness ---
    bmp8 *copie_bright = bmp8_copy_image(image, "03_brightness.bmp");
    bmp8_brightness(copie_bright, 50);
    bmp8_save_image("03_brightness.bmp", copie_bright);
    print_histogram_info(copie_bright, "brightness");

    unsigned int *hist_bright = bmp8_computeHistogram(copie_bright);
    unsigned int *cdf_bright = bmp8_computeCDF(hist_bright);
    actualiser(hist_bright);
    bmp8_equalize(copie_bright, cdf_bright);
    actualiser(cdf_bright);
    bmp8_save_image("04_brightness_equalized.bmp", copie_bright);
    print_histogram_info(copie_bright, "brightness equalized");
    actualiser(copie_bright);

    actualiser(image);
    printf("=== Fin test histogramme 8 bits ===\n");
}

void test_histogram_24bits(void)
{
    printf("=== Test histogramme 24 bits ===\n");

    bmp24 *image = bmp24_loadImage("flowers_color.bmp");
    if (image == NULL)
    {
        printf("Erreur chargement image\n");
        return;
    }
    print_histogram_info_24(image, "original");

    // --- Negative ---
    bmp24 *copie_neg = bmp24_copy_image(image, "05_negative.bmp");
    bmp24_negative(copie_neg);
    bmp24_saveImage(copie_neg, "05_negative.bmp");
    print_histogram_info_24(copie_neg, "negative");

    bmp24_equalize(copie_neg);
    bmp24_saveImage(copie_neg, "06_negative_equalized.bmp");
    print_histogram_info_24(copie_neg, "negative equalized");
    actualiser(copie_neg);

    // --- Brightness ---
    bmp24 *copie_bright = bmp24_copy_image(image, "07_brightness.bmp");
    bmp24_brightness(copie_bright, 50);
    bmp24_saveImage(copie_bright, "07_brightness.bmp");
    print_histogram_info_24(copie_bright, "brightness");

    bmp24_equalize(copie_bright);
    bmp24_saveImage(copie_bright, "08_brightness_equalized.bmp");
    print_histogram_info_24(copie_bright, "brightness equalized");
    actualiser(copie_bright);

    actualiser(image);
    printf("=== Fin test histogramme 24 bits ===\n");
}

void print_histogram_info_24(bmp24 *image, const char *label)
{
    int min_val = -1;
    int max_val = -1;
    double moyenne = 0;
    int total = image->width * image->height;

    for (int i = 0; i < image->height; i++)
    {
        for (int j = 0; j < image->width; j++)
        {
            int y = (int)(0.299 * image->data[i][j].red + 0.587 * image->data[i][j].green + 0.114 * image->data[i][j].blue);
            if (min_val == -1 || y < min_val)
                min_val = y;
            if (y > max_val)
                max_val = y;
            moyenne += y;
        }
    }
    moyenne /= total;

    printf("[%s] min=%d | max=%d | moyenne=%.2f\n", label, min_val, max_val, moyenne);
}