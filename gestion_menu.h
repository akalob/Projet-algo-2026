#ifndef gestion_menu_H
#define gestion_menu_H

#include <stdio.h>
#include <time.h>
#include <ctype.h>
#include "image_24_bits.h"
#include "image_8_bits.h"
#include "test.h"
#include "memoire.h"

void attendre(clock_t ms);
void afficher_menu(void);
void gestion_sous_menu(int result);
void afficher_info(void);
void appliquer_filtre(void);
void sauvegarder_image(void);
void charger_image(void);
void copier_image(void);
void equilibre_image(void);
void test_fonct(void);

#endif
