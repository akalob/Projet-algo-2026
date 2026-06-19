#ifndef _MEMOIRE_H
#define _MEMOIRE_H

#include "image_8_bits.h"
#include "image_24_bits.h"
#include "memoire.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#define Sleep(ms) usleep((ms) * 1000)
#endif

extern int taille_liste;

typedef enum
{
    bmp_8 = 1,
    bmp_24 = 2,
    simple = 3,
    data_pixel = 4,
    data_YUV = 5,
    chemin_p = 6,
} image_type;

typedef struct LIST
{
    void *pointeur;
    int type;
    int height;
    char *nom;
    struct LIST *suivant;
} list;

typedef struct CHEMIN
{
    int position;
    void *pointeur;
    char *nom;
    struct CHEMIN *suivant;
} chemin;

void modifier_list(void *pointeur, int type, int height, const char *name);
void sortir(int a);
void actualiser(void *pointeur);
list *recherche(char *name);
int afficher_chemin(void);
void modifier_chemin(void *pointeur, const char *nom);
chemin *chercher(int position);
void vider_buffer(void);
void free_chemin(chemin *nods);
#endif
