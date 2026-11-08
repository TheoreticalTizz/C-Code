#include <stdlib.h>
#include "image.h"
#include "memory.h"
#include "bitmap.h"


// 1 if the pixel's R + G + B is above the threshold, else 0.
static int is_bright_pixel(unsigned char *pixel){
    return pixel[RED] + pixel[GREEN] + pixel[BLUE] > COLOUR_THRESHOLD;
}

// Fill the array with 1s and 0s based on the brightness of the pixels in the image.
static void threshold_image(Bmp *image, unsigned char ** array){
    //Move through the row
    for(unsigned int row =0; row < image->height; row++){
        //Move through the col
        for(unsigned int col = 0; col < image->width; col++){
            array[row][col] = is_bright_pixel(image->pixels[row][col]) ? PIXEL_ON : PIXEL_OFF;
        }
    }
}

// Load a BMP image and convert it into a grid of 1s and 0s.
void load_image(char *location, Image_Struct *image_out){
    Bmp image = read_bmp(location);
    unsigned char ** array = allocate_grid(image.height, image.width);
    threshold_image(&image, array);
    image_out->height = image.height;
    image_out->width = image.width;
    image_out->image_array = array;
    free_bmp(image);
}

// Allocate a grid of unsigned char with the same dimensions as the image.
unsigned char **allocate_grid(unsigned int height, unsigned int width){
    unsigned char ** grid = malloc(height * sizeof(unsigned char *));
    malloc_memory_check(grid);
    for(unsigned int i = 0; i < height; i++){
        grid[i] = malloc(width * sizeof(unsigned char));
        malloc_memory_check(grid[i]);
    }
    return grid;
}

// Free a grid made by allocate_grid.
void free_grid(unsigned char **grid, unsigned int height){
    for(unsigned int row = 0; row < height; row++){
        free(grid[row]);
    }
    free(grid);
}

// Free the grid made by load_image.
void free_image(Image_Struct *image){
    free_grid(image->image_array, image->height);
    image->image_array = NULL;
}