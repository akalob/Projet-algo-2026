#include "memoire.h"

typedef struct LIST{
    void * image;
    int type;
    struct LIST * suivant;
}list;

static list *memoire_globale = NULL;

void modifier_list(void * image, int type){
    list * a = malloc(sizeof(list));
    if (a == NULL){
        fprintf(stderr, "Erreur d'allocation de mémoire dans modifier_list : %s\n", strerror(errno));
        sortir(1);
    }
    a->suivant = memoire_globale;
    memoire_globale = a;
    a->image = image;
    a->type = type;
}

void sortir(int a){
    if (memoire_globale == NULL){
        exit(a);
    }
    list * temp;
    while(1){
        temp = memoire_globale->suivant;
        if (memoire_globale->type == bmp_8){
        bmp8_free_image(memoire_globale->image);
        }
        free(memoire_globale);
        memoire_globale = temp;
        if (memoire_globale == NULL){
            exit(a);
        }
    }
}

void actualiser(void * image){
    if (memoire_globale == NULL){
        errno = EIO;
        fprintf(stderr, "Tentative d'actualiser memoire_globale alors qu'elle est NULL dans actualiser: %s\n", strerror(errno));
        sortir(1);
    }
    list * temp = memoire_globale;
    list * previous = NULL;
    while (temp->image != image){
        if (temp->suivant == NULL){
            errno = EIO;
            fprintf(stderr, "Impossible de trouver le pointeur dans actualiser : %s\n", strerror(errno));
            sortir(1);
        }
        previous = temp;
        temp = temp->suivant;
    }
    if (temp->type == bmp_8){
        bmp8_free_image(image);
    }
    else if (temp->type == bmp_24){
        // je n'ai pas encore fais free_bmp_24
    } 
    else {
        errno = EIO;
        fprintf(stderr, "Erreur : pas de type dans actualiser : %s\n", strerror(errno));
        sortir(1);
    }
    list * next = temp->suivant;
    if (previous != NULL){
        previous->suivant = next;
    }
    else {
        memoire_globale = next;
    }
    free(temp);
    temp = NULL;
}