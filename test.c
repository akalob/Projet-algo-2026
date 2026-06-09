#include "test.h"

void fonction_principale_bmp8(void){
    bmp8 * image = bmp8_load_image("barbara_gray (1).bmp");
    bmp8 * image2  = bmp8_copy_image(image);
    bmp8_print_info(image);
    bmp8_brightness(image2, 200); 
    bmp8_save_image("barbara_copie_brightness.bmp", image2);
}

void fonction_principale_bmp24(void){
    bmp24 * image24b = bmp24_loadImage("flowers_color.bmp");
  bmp24 * image24b2 = bmp24_copy_image(image24b);
  bmp24_negative(image24b2);
  bmp24_saveImage(image24b2, "copie_negative_flowers.bmp");
}

void affichage_erreur_copieImage_bmp24(void){
    // 1. Chargement de l'originale
    bmp24 * imageOriginale = bmp24_loadImage("flowers_color.bmp");
    bmp24_printInfo(imageOriginale, "imageOriginale");

    // 2. Copie et modification
    bmp24 * imageCopie = bmp24_copy_image(imageOriginale);
    bmp24_negative(imageCopie);
    bmp24_printInfo(imageCopie, "imageCopie");

    // 3. Sauvegarde
    printf("--- ÉCRITURE DU FICHIER ---\n");
    bmp24_saveImage(imageCopie, "copie_negative_flowers.bmp");
}

void test_ensemble_des_fonctions_bmp8(void){
    const char *image_entree = "barbara_gray (1).bmp";
    
    printf("==================================================\n");
    printf("    TESTS VISUELS ET SAUVEGARDES AUTOMATIQUES     \n");
    printf("==================================================\n\n");

    // 1. Chargement de la source
    printf("[MOTEUR] Chargement de la source %s...\n", image_entree);
    bmp8 *img_origine = bmp8_load_image(image_entree);
    
    if (img_origine == NULL) {
        fprintf(stderr, "❌ Impossible de charger l'image de test.\n");
        sortir(1);
    }
    printf("✅ Image source prête.\n\n");

    // --- TRANSFORMATION 1 : NÉGATIF ---
    printf("[LOG] Application : Négatif...\n");
    bmp8 *img_neg = bmp8_copy_image(img_origine);
    if (img_neg != NULL) {
        bmp8_negative(img_neg);
        bmp8_save_image("01_test_8bit_negative.bmp", img_neg);
        printf("       -> 💾 Sauvegardé : 01_test_8bit_negative.bmp\n");
    }

    // --- TRANSFORMATION 2 : LUMINOSITÉ (Facile à valider) ---
    printf("\n[LOG] Application : Luminosité (+80)...\n");
    bmp8 *img_lum = bmp8_copy_image(img_origine);
    if (img_lum != NULL) {
        bmp8_brightness(img_lum, 80); // +80 permet de voir directement si les blancs saturent proprement
        bmp8_save_image("02_test_8bit_brightness.bmp", img_lum);
        printf("       -> 💾 Sauvegardé : 02_test_8bit_brightness.bmp\n");
    }

    // --- TRANSFORMATION 3 : SEUILLAGE (Le plus facile à checker) ---
    printf("\n[LOG] Application : Seuillage (Seuil strict à 128)...\n");
    bmp8 *img_seuil = bmp8_copy_image(img_origine);
    if (img_seuil != NULL) {
        bmp8_threshold(img_seuil, 128); // Moitié noir / Moitié blanc
        bmp8_save_image("03_test_8bit_threshold.bmp", img_seuil);
        printf("       -> 💾 Sauvegardé : 03_test_8bit_threshold.bmp\n");
    }

    // --- TRANSFORMATIONS CONVOLUTIONS (Filtres) ---
    printf("\n[LOG] Lancement de la suite des filtres de convolution...\n");

    struct {
        int id;
        const char *nom;
        const char *fichier_sortie;
    } filtres[] = {
        { boxBlur,      "Box Blur",      "04_test_8bit_filter_boxBlur.bmp" },
        { gaussianBlur, "Gaussian Blur", "05_test_8bit_filter_gaussianBlur.bmp" },
        { outline,      "Outline",       "06_test_8bit_filter_outline.bmp" },
        { emboss,       "Emboss",        "07_test_8bit_filter_emboss.bmp" },
        { sharpen,      "Sharpen",       "08_test_8bit_filter_sharpen.bmp" }
    };

    int nb_filtres = sizeof(filtres) / sizeof(filtres[0]);

    for (int i = 0; i < nb_filtres; i++) {
        bmp8 *img_filtree = bmp8_copy_image(img_origine);
        if (img_filtree == NULL) continue;

        bmp8_changement_image(img_filtree, filtres[i].id);
        bmp8_save_image(filtres[i].fichier_sortie, img_filtree);
        printf("       -> 💾 Sauvegardé [%s] : %s\n", filtres[i].nom, filtres[i].fichier_sortie);
    }

    printf("\n==================================================\n");
    printf("  🎉 FIN. Tous les fichiers de contrôle sont prêts !\n");
    printf("==================================================\n");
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

void test_ensemble_fonction_bmp24(void) {
    const char *image_entree = "flowers_color.bmp"; // Assure-toi de l'extension (.bmp)
    
    printf("\n==================================================\n");
    printf("    TESTS VISUELS AUTOMATIQUES - MODULE BMP 24    \n");
    printf("==================================================\n\n");

    // 1. Test du chargement (Utilise implicitement allocate, readPixelData, etc.)
    printf("[MOTEUR] Chargement de l'image source : %s...\n", image_entree);
    bmp24 *img_origine = bmp24_loadImage(image_entree);
    
    if (img_origine == NULL) {
        fprintf(stderr, "❌ Erreur : Impossible de charger %s. Fin des tests BMP24.\n", image_entree);
        return;
    }
    printf("✅ Image source chargée avec succès (%dx%d).\n\n", img_origine->width, img_origine->height);

    // --- TEST 1 : NÉGATIF ---
    printf("[LOG] Application : Négatif...\n");
    bmp24 *img_neg = bmp24_copy_image(img_origine);
    if (img_neg != NULL) {
        bmp24_negative(img_neg);
        bmp24_saveImage(img_neg, "01_test_24bit_negative.bmp");
        printf("       -> 💾 Sauvegardé : 01_test_24bit_negative.bmp\n");
    }

    // --- TEST 2 : NIVEAUX DE GRIS (GRAYSCALE) ---
    printf("\n[LOG] Application : Grayscale (Niveaux de gris)...\n");
    bmp24 *img_gray = bmp24_copy_image(img_origine);
    if (img_gray != NULL) {
        bmp24_grayscale(img_gray);
        bmp24_saveImage(img_gray, "02_test_24bit_grayscale.bmp");
        printf("       -> 💾 Sauvegardé : 02_test_24bit_grayscale.bmp\n");
    }

    // --- TEST 3 : LUMINOSITÉ (+80) ---
    printf("\n[LOG] Application : Luminosité (+80)...\n");
    bmp24 *img_lum = bmp24_copy_image(img_origine);
    if (img_lum != NULL) {
        bmp24_brightness(img_lum, 80);
        bmp24_saveImage(img_lum, "03_test_24bit_brightness.bmp");
        printf("       -> 💾 Sauvegardé : 03_test_24bit_brightness.bmp\n");
    }

    // --- TEST 4 : FILTRES DE CONVOLUTION ---
    printf("\n[LOG] Lancement des filtres de convolution (BMP24)...\n");

    // Tableau de structures pour automatiser le test des filtres
    struct {
        int id;
        const char *nom;
        const char *fichier_sortie;
    } filtres[] = {
        { boxBlur,      "Box Blur",      "04_test_24bit_filter_boxBlur.bmp" },
        { gaussianBlur, "Gaussian Blur", "05_test_24bit_filter_gaussianBlur.bmp" },
        { outline,      "Outline",       "06_test_24bit_filter_outline.bmp" },
        { emboss,       "Emboss",        "07_test_24bit_filter_emboss.bmp" },
        { sharpen,      "Sharpen",       "08_test_24bit_filter_sharpen.bmp" }
    };

    int nb_filtres = sizeof(filtres) / sizeof(filtres[0]);

    for (int i = 0; i < nb_filtres; i++) {
        printf("  -> Filtrage en cours : %s...\n", filtres[i].nom);
        
        bmp24 *img_filtree = bmp24_copy_image(img_origine);
        if (img_filtree == NULL) continue;

        // Appel de ta fonction globale de filtrage
        bmp24_apply_filter(img_filtree, filtres[i].id);
        
        // Sauvegarde du résultat
        bmp24_saveImage(img_filtree, filtres[i].fichier_sortie);
        printf("       💾 Sauvegardé : %s\n", filtres[i].fichier_sortie);
    }

    printf("\n==================================================\n");
    printf("  🎉 FIN DES TESTS BMP24. Fichiers de contrôle prêts !\n");
    printf("==================================================\n");
}