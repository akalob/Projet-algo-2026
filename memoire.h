#ifndef _MEMOIRE_H
#define _MEMOIRE_H

#include "image_8_bits.h"
#include "image_24_bits.h"
#include "memoire.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

typedef enum{
    bmp_8 = 1,
    bmp_24 = 2,
    simple = 3,
    data_pixel = 4,
    data_YUV = 5
}image_type;

typedef struct LIST{
    void * pointeur;
    int type;
    int height;
    char* nom;
    struct LIST * suivant;
}list;

void modifier_list(void * pointeur, int type, int height, const char *name);
void sortir(int a);
void actualiser(void * pointeur);
list * recherche (char *name);

#endif
