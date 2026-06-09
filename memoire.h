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
    simple = 3
}image_type;

void modifier_list(void * pointeur, int type);
void sortir(int a);
void actualiser(void * pointeur);

#endif
