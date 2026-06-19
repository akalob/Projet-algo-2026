#ifndef gestion_menu_H
#define gestion_menu_H

#include <stdio.h>
#include <ctype.h>
#include "image_24_bits.h"
#include "image_8_bits.h"
#include "test.h"
#include "memoire.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#define Sleep(ms) usleep((ms) * 1000)
#endif
#include <stdbool.h>

void afficher_menu(void);
void gestion_sous_menu(int result);
void afficher_info(void);
void appliquer_filtre(void);
void sauvegarder_image(void);
void charger_image(void);
void copier_image(void);
void equilibre_image(void);
void test_fonct(void);
list *trouver_image_utilisteur(int type);
void montrer_les_images(void);
int minimum(int a, int b);
bool levenshtein_technique(const char *a, const char *b, int max);

#endif
