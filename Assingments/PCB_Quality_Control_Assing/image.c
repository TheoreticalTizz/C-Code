#include <stdlib.h>
#include "image.h"
#include "memory.h"

void load_image(char *location, Image_Struct *image_out){
    Bmp image = read_bmp(location);
    unsigned char ** array = load_array(&image);
    fill_array(&image, array);
    image_out->height = image.height;
    image_out->width = image.width;
    image_out->image_array = array;
    free_bmp(image);
}

unsigned char ** load_array(Bmp *image){
    unsigned char ** grid = malloc(image->height * sizeof(unsigned char *));
    malloc_memory_check(grid);
    for(unsigned int i = 0; i < image->height; i++){
        grid[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(grid[i]);
    }
    return grid;
}

void fill_array(Bmp *image, unsigned char ** array){//start at bottom left is RED + GREEN + BLUE > 381
    //itterate through the y
    for(unsigned int i =0; i< image->height; i++){
        //itterarte through the x
        for(unsigned int j = 0; j< image->width; j++){
            if(image->pixels[i][j][RED] + image->pixels[i][j][GREEN] + image->pixels[i][j][BLUE] > COLOUR_THRESHOLD){
                array[i][j] = 1;
            }
            else{
                array[i][j] = 0;
            }
        }
    }
}

void free_image(Image_Struct *image){
    for(unsigned int i = 0; i < image->height; i++){
        free(image->image_array[i]);
    }
    free(image->image_array);
    image->image_array = NULL;
}