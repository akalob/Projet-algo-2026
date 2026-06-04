#include "gestion_menu.h"
#include "image_8_bits.h"
#include "memoire.h"
#include <stdio.h>


int main(){
    bmp8 * image = bmp8_load_image("barbara_gray (1).bmp");
    bmp8_save_image("barbara_copie.bmp", image);
    bmp8_print_info(image);
    bmp8_negative(image);
    bmp8_save_image("barbara_copie_negative.bmp", image);
    free(image);
    return 0;
}