#include "gestion_menu.h"
int somme = 0;

void afficher_menu(void)
{
    somme++;
    if (somme == 50)
    {
        fprintf(stdout, "Veuillez relancer le programme\n");
        sortir(0);
    }
    int result = 0;
    while (result < 1 || result > 7)
    {
        fprintf(stdout, "Veuillez choisir une option : \n");
        Sleep(25);
        fprintf(stdout, "\t1. Ouvrir une image\n");
        Sleep(25);
        fprintf(stdout, "\t2. Sauvegarder une image\n");
        Sleep(25);
        fprintf(stdout, "\t3. Appliquer un filtre\n");
        Sleep(25);
        fprintf(stdout, "\t4. Afficher les informations de l'image\n");
        Sleep(25);
        fprintf(stdout, "\t5. Copier image\n");
        Sleep(25);
        fprintf(stdout, "\t6. Equilibrer l'image\n");
        Sleep(25);
        fprintf(stdout, "\t7. Afficher liste des images en memoire\n");
        Sleep(25);
        fprintf(stdout, "\t8. Utiliser les fonctions test\n");
        Sleep(25);
        fprintf(stdout, "\t9. Quitter\n");
        Sleep(25);
        scanf("%d", &result);
        vider_buffer();
        if (result > 0 && result < 10)
        {
            fprintf(stdout, ">>> Votre choix : %d\n", result);
            Sleep(1000);
            gestion_sous_menu(result);
            sortir(0);
        }
        fprintf(stdout, "Choix invalide\n");
        Sleep(2500);
    }
    sortir(0);
}

void charger_image(void)
{
    char s[100];
    fprintf(stdout, "Chemin du fichier : ");
    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")] = '\0';
    for (int i = 0; s[i] != '\0'; i++)
    {
        s[i] = tolower(s[i]);
    }
    if (levenshtein_technique(s, "barbara", 3) == TRUE || levenshtein_technique(s, "barbara_gray.bmp", 3) == TRUE || levenshtein_technique(s, "barbara gray", 3) == TRUE)
    {
        list *fichier = recherche("barbara_gray.bmp");
        if (fichier != NULL)
        {
            fprintf(stdout, "Image deja charger \n");
            Sleep(2000);
            afficher_menu();
        }
        bmp8_load_image("barbara_gray.bmp");
        fprintf(stdout, "Image chargee avec succes !\n");
        list *fichier_1 = recherche("barbara_gray.bmp");
        modifier_chemin(fichier_1->pointeur, fichier_1->nom);
        Sleep(1000);
        afficher_menu();
    }

    if (levenshtein_technique(s, "flower", 3) == TRUE || levenshtein_technique(s, "flowers_color.bmp", 3) == TRUE || levenshtein_technique(s, "flowers color", 3) == TRUE)
    {
        list *fichier = recherche("flowers_color.bmp");
        if (fichier != NULL)
        {
            fprintf(stdout, "Image deja charger \n");
            Sleep(2000);
            afficher_menu();
        }
        bmp24_loadImage("flowers_color.bmp");
        fprintf(stdout, "Image chargee avec succes !\n");
        list *fichier_1 = recherche("flowers_color.bmp");
        modifier_chemin(fichier_1->pointeur, fichier_1->nom);
        Sleep(1000);
        afficher_menu();
    }

    fprintf(stdout, "Choix invalide\n");
    Sleep(2000);
    afficher_menu();
}

void sauvegarder_image(void)
{
    list *fichier = trouver_image_utilisteur(0);
    if (strcmp(fichier->nom, "barbara_gray.bmp") == 0 || strcmp(fichier->nom,"flowers_color.bmp") == 0){
        fprintf(stdout, "Ne touchez pas aux fichiers originaux");
        Sleep(2000);
        afficher_menu();
    }
    if (fichier->type == bmp_8)
    {
        bmp8_save_image(fichier->nom, fichier->pointeur);
        fprintf(stdout, "Image sauvegardee avec succes !\n");
        Sleep(1000);
        afficher_menu();
    }
    else if (fichier->type == bmp_24)
    {
        bmp24_saveImage(fichier->pointeur, fichier->nom);
        fprintf(stdout, "Image sauvegardee avec succes !\n");
        Sleep(1000);
        afficher_menu();
    }
}

void appliquer_filtre(void)
{
    list *fichier = trouver_image_utilisteur(0);
    if (strcmp(fichier->nom, "barbara_gray.bmp") == 0 || strcmp(fichier->nom,"flowers_color.bmp") == 0){
        fprintf(stdout, "Ne modifiez pas les fichiers originaux");
        Sleep(2000);
        afficher_menu();
    }
    fprintf(stdout, "Veuillez choisir un filtre :");
    Sleep(25);
    fprintf(stdout, "\n\t1. Negatif\n");
    Sleep(25);
    fprintf(stdout, "\t2. Luminosite\n");
    Sleep(25);
    fprintf(stdout, "\t3. Binarisation\n");
    Sleep(25);
    fprintf(stdout, "\t4. Flou\n");
    Sleep(25);
    fprintf(stdout, "\t5. Flou gaussien\n");
    Sleep(25);
    fprintf(stdout, "\t6. Nettete\n");
    Sleep(25);
    fprintf(stdout, "\t7. Contours\n");
    Sleep(25);
    fprintf(stdout, "\t8. Relief\n");
    Sleep(25);
    fprintf(stdout, "\t9. Retourner au menu precedent\n");
    Sleep(25);
    int choix = 0;
    scanf("%d", &choix);
    vider_buffer();
    if (choix > 0 && choix < 10)
    {
        fprintf(stdout, ">>> Votre choix : %d\n", choix);
        if (choix == 9)
        {
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 1)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_negative(fichier->pointeur);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_negative(fichier->pointeur);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 2)
        {
            int value = 0;
            fprintf(stdout, "Choisissez une valeur entre 0 et 255: ");
            scanf("%d", &value);
            vider_buffer();
            if (fichier->type == bmp_8)
            {
                bmp8_brightness(fichier->pointeur, value);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_brightness(fichier->pointeur, value);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 3)
        {
            int value = 0;
            fprintf(stdout, "Choisissez une valeur entre 0 et 255: ");
            scanf("%d", &value);
            vider_buffer();
            if (fichier->type == bmp_8)
            {
                bmp8_threshold(fichier->pointeur, value);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_threshold(fichier->pointeur, value);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 4)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_changement_image(fichier->pointeur, boxBlur);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_apply_filter(fichier->pointeur, boxBlur);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 5)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_changement_image(fichier->pointeur, gaussianBlur);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_apply_filter(fichier->pointeur, gaussianBlur);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 6)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_changement_image(fichier->pointeur, sharpen);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_apply_filter(fichier->pointeur, sharpen);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 7)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_changement_image(fichier->pointeur, outline);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_apply_filter(fichier->pointeur, outline);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
        if (choix == 8)
        {
            if (fichier->type == bmp_8)
            {
                bmp8_changement_image(fichier->pointeur, emboss);
                fprintf(stdout, "Filtre applique avec succes !\n");
                Sleep(1000);
                afficher_menu();
            }
            bmp24_apply_filter(fichier->pointeur, emboss);
            fprintf(stdout, "Filtre applique avec succes !\n");
            Sleep(1000);
            afficher_menu();
        }
    }
}

void afficher_info(void)
{
    list *fichier = trouver_image_utilisteur(0);
    if (fichier->type != bmp_8)
    {
        fprintf(stdout, "Acces aux informations limite aux fichier de type 8 bits\n");
        Sleep(2000);
        afficher_menu();
    }
    bmp8_print_info(fichier->pointeur);
    Sleep(1000);
    fprintf(stdout, "Appuyer sur entrer pour continuer ...\n");
    getchar();
    afficher_menu();
}

void copier_image(void)
{
    list *fichier = trouver_image_utilisteur(0);
    fprintf(stdout, "Choisissez un nom :");
    char d[100];
    fgets(d, sizeof(d), stdin);
    d[strcspn(d, "\n")] = '\0';
    list *nom = recherche(d);
    if (nom != NULL)
    {
        fprintf(stdout, "Une image existe deja avec ce nom\n");
        Sleep(2000);
        afficher_menu();
    }
    if (fichier->type == bmp_8)
    {
        bmp8_copy_image(fichier->pointeur, d);
        modifier_chemin(fichier->pointeur, d);
        fprintf(stdout, "Image copiee avec succes !\n");
        Sleep(1000);
        afficher_menu();
    }
    bmp24_copy_image(fichier->pointeur, d);
    modifier_chemin(fichier->pointeur, d);
    fprintf(stdout, "Image copiee avec succes !\n");
    Sleep(1000);
    afficher_menu();
}

void equilibre_image(void)
{
    list *fichier = trouver_image_utilisteur(0);
    if (strcmp(fichier->nom, "barbara_gray.bmp") == 0 || strcmp(fichier->nom,"flowers_color.bmp") == 0){
        fprintf(stdout, "Ne modifiez pas les fichiers originaux");
        Sleep(2000);
        afficher_menu();
    }
    if (fichier->type == bmp_8)
    {
        bmp8_gestion_histo(fichier->pointeur);
        fprintf(stdout, "Image equilibree avec succes !\n");
        Sleep(1000);
        afficher_menu();
    }
    bmp24_equalize(fichier->pointeur);
    fprintf(stdout, "Image equilibree avec succes !\n");
    Sleep(1000);
    afficher_menu();
}

void test_fonct(void)
{
    fprintf(stdout, "Choisissez un test : ");
    fprintf(stdout, "\n\t1. Test des fonctions bmp8");
    Sleep(25);
    fprintf(stdout, "\n\t2. Test des histogrammes bmp8");
    Sleep(25);
    fprintf(stdout, "\n\t3. Afficher ensemble des informations bmp8");
    Sleep(25);
    fprintf(stdout, "\n\t4. Afficher informations histogrammes bmp8");
    Sleep(25);
    fprintf(stdout, "\n\t5. Test des fonctions bmp24");
    Sleep(25);
    fprintf(stdout, "\n\t6. Test des histogrammes bmp24");
    Sleep(25);
    fprintf(stdout, "\n\t7. Afficher ensemble des informations bmp24");
    Sleep(25);
    fprintf(stdout, "\n\t8. Afficher informations histogrammes bmp24");
    Sleep(25);
    fprintf(stdout, "\n\t9. Retour\n");
    Sleep(25);
    int a = 0;
    scanf("%d", &a);
    vider_buffer();
    if (a < 1 || a > 9)
    {
        fprintf(stdout, "\nChoix invalide\n");
        Sleep(2000);
        afficher_menu();
    }
    fprintf(stdout, "Votre choix >> %d\n", a);
    Sleep(50);
    if (a == 1)
    {
        test_ensemble_des_fonctions_bmp8();
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 2)
    {
        test_histogram_8bits();
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 3)
    {
        list *fichier = trouver_image_utilisteur(bmp_8);
        bmp8_printInfo(fichier->pointeur, fichier->nom);
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 4)
    {
        list *fichier = trouver_image_utilisteur(bmp_8);
        print_histogram_info(fichier->pointeur, fichier->nom);
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 5)
    {
        test_ensemble_fonction_bmp24();
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 6)
    {
        test_histogram_24bits();
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 7)
    {
        list *fichier = trouver_image_utilisteur(bmp_24);
        bmp24_printInfo(fichier->pointeur, fichier->nom);
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 8)
    {
        list *fichier = trouver_image_utilisteur(bmp_24);
        print_histogram_info_24(fichier->pointeur, fichier->nom);
        Sleep(7000);
        fprintf(stdout, "\n\n\n\n\n");
        afficher_menu();
    }
    if (a == 9)
    {
        Sleep(1000);
        afficher_menu();
    }
}

void gestion_sous_menu(int result)
{
    if (result == 1)
    {
        charger_image();
    }
    else if (result == 2)
    {
        sauvegarder_image();
    }
    else if (result == 3)
    {
        appliquer_filtre();
    }
    else if (result == 4)
    {
        afficher_info();
    }
    else if (result == 5)
    {
        copier_image();
    }
    else if (result == 6)
    {
        equilibre_image();
    }
    else if (result == 7)
    {
        montrer_les_images();
    }
    else if (result == 8)
    {
        test_fonct();
    }
    else if (result == 9)
    {
        fprintf(stdout, "/Fin de programme/\n");
        Sleep(1000);
        sortir(0);
    }
    afficher_menu();
}

list *trouver_image_utilisteur(int type)
{
    fprintf(stdout, "Choisir une image (entrer un numero): \n");
    int im = afficher_chemin();
    if (im == 0)
    {
        Sleep(1000);
        afficher_menu();
    }
    int a = 0;
    scanf("%d", &a);
    vider_buffer();
    if (a < 1 || a > taille_liste)
    {
        fprintf(stdout, "Ce numero ne correspond a aucun fichier\n");
        Sleep(2000);
        afficher_menu();
    }
    fprintf(stdout, "Votre choix >> %d\n", a);
    Sleep(1000);
    chemin *p = chercher(a);
    if (p == NULL)
    {
        fprintf(stdout, "Position introuvable\n");
        Sleep(2000);
        afficher_menu();
    }
    list *fichier = recherche(p->nom);
    if (fichier == NULL)
    {
        fprintf(stdout, "\nFichier introuvable\n");
        Sleep(2000);
        afficher_menu();
    }
    if (type != 0)
    {
        if (fichier->type != type)
        {
            fprintf(stdout, "Le type de l'image est incorrect\n");
            Sleep(2000);
            afficher_menu();
        }
    }
}

void montrer_les_images(void)
{
    int a = afficher_chemin();
    if (a == 0)
    {
        Sleep(2000);
        afficher_menu();
    }
    Sleep(25);
    fprintf(stdout, "Appuyer sur ENTRER pour continuer ...");
    getchar();
    afficher_menu();
}

bool levenshtein_technique(const char *a, const char *b, int max)
{
    if (a == NULL || b == NULL)
    {
        errno = EINVAL;
        fprintf(stderr, "Erreur les arguments sont NULL dans levenshtein_technique : %s\n", strerror(errno));
        sortir(1);
    }
    size_t t1 = strlen(a) + 1;
    size_t t2 = strlen(b) + 1;
    int tab[t1][t2];
    for (int i = 0; i < t1; i++)
    {
        tab[i][0] = i;
    }
    for (int j = 0; j < t2; j++)
    {
        tab[0][j] = j;
    }
    for (int i = 1; i < t1; i++)
    {
        for (int j = 1; j < t2; j++)
        {
            if (a[i - 1] == b[j - 1])
            {
                tab[i][j] = tab[i - 1][j - 1];
            }
            else
            {
                int min = minimum(tab[i][j - 1], tab[i - 1][j]);
                min = minimum(min, tab[i - 1][j - 1]);
                tab[i][j] = min + 1;
            }
        }
    }
    if (tab[t1 - 1][t2 - 1] > max)
    {
        return FALSE;
    }
    return TRUE;
}

int minimum(int a, int b)
{
    if (a < b)
    {
        return a;
    }
    return b;
}