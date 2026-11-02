#ifndef SUBFUNCTIONS_H
#define SUBFUNCTIONS_H

#include "bitmap.h"

//Thresholded image: image_array[row][col] is 1 (bright) or 0 (dark)
typedef struct {
    unsigned int height;
    unsigned int width;
    unsigned char** image_array;
} Image_Struct;

//Function Call
void load_image(char *location, Image_Struct *image_out);
void check_threshold(void);
void template_mode(void);
void list_mode(void);
void connection_mode(void);
unsigned char ** load_array(Bmp *image);
void malloc_memory_check(void *pointer);
void fill_array(Bmp *image, unsigned char ** array);
void free_image(Image_Struct *image);

#endif