#ifndef _TEST_H_
#define _TEST_H_

#include "gestion_menu.h"
#include "image_8_bits.h"
#include "image_24_bits.h"
#include "memoire.h"
#include <stdio.h>

void fonction_principale_bmp8(void);
void test_ensemble_des_fonctions_bmp8(void);
void fonction_principale_bmp24(void);
void affichage_erreur_copieImage_bmp24(void);
void bmp24_printInfo(const bmp24 * image, const char * nom_variable);
void test_ensemble_fonction_bmp24(void);
void test_histogram_8bits(void);
void print_histogram_info(bmp8 *image, const char *label);
void test_histogram_24bits(void);
void print_histogram_info_24(bmp24 *image, const char *label);

#endif