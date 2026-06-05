#include "gestion_menu.h"
#include "image_8_bits.h"
#include "memoire.h"
#include <stdio.h>


int main(){
    bmp8 * image = bmp8_load_image("barbara_gray (1).bmp");
    bmp8 * image2  = bmp8_copy_image(image);
    bmp8_print_info(image);
    bmp8_brightness(image2, 200);
    bmp8_save_image("barbara_copie_brightness.bmp", image2);
    sortir(0);
}