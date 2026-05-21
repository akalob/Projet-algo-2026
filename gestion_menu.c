#include "gestion_menu.h"

//affichage du menu
int afficher_menu(void) {
    printf("Veuillez choisir une option : \n");   // \n sert à sauter une ligne
    printf("\t1. Ouvrir une image\n");   // \t sert à faire une tabulation
    printf("\t2. Sauvegarder une image\n");
    printf("\t3. Appliquer un filtre\n");
    printf("\t4. Afficher les informations de l'image\n");
    printf("\t5. Quitter\n");
    int a = 0;
    scanf("%d", &a);
    if (a > 0 && a < 6) {
            printf(">>> Votre choix : %d\n", a);
            attendre(1);
            return a;
        }
    printf("Choix invalide\n");
    attendre(2);
    return 0;
}

//attendre le nombre de seconde demandé
void attendre(time_t temps) { // time_t plutôt que int car time_t est plus grand
    time_t debut = time(NULL); //time(NULL) prend le temps à l'instant t en seconde), c'est dans la librairie time.h
    while(time(NULL) - debut < temps){}
}