#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bitmap.h"

//Function Call
void load_image(char *location, Image_Struct *image_out);
void check_threshold(void);
void template_mode(void);
void list_mode(void);
void connection_mode(void);
unsigned char ** load_array(Bmp *image);
void malloc_memory_check(void *pointer);
void fill_array(Bmp *image, unsigned char ** *array);

typedef struct {
    unsigned int height;
    unsigned int width;
    unsigned char** image_array
} Image_Struct;


int main_test(int argc, char *argv[]) 
{
    if (argc != 4){
        printf("Invalid arguements!\n");
        return 1;

    }

    
    // Mode //
    if(strlen(argv[1]) != 1){
        printf("Invalid mode selected!\n");
        return 1;
    }
    switch (argv[1][0]) {
    case 't':

        // template mode
        break;
    case 'l':
        // load image
            Image_Struct image;
            load_image(&argv[3], &image);
    
        // list mode
        break;
    case 'c':
        // load image
    
        // connections mode
        break;
    default:                            // any other single char, e.g. "x"
        printf("Invalid mode selected!\n");
        return 1;
    }
    return 0;
}


/*////// Functions Prototyping \\\\\\*/

void load_image(char *location, Image_Struct *image_out){
    Bmp image = read_bmp(location);
    unsigned char ** *array = load_array(&image);
    fill_array(&image, array);
    image_out->height = image.height;
    image_out->width = image.width;
    image_out->image_array = array;
}

void check_threshold(void){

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

void fill_array(Bmp *image, unsigned char ** *array){//start at bottom left is RED + GREEN + BLUE > 381
    //itterate through the y
    for(int i =0; i< image->height; i++){
        //itterarte through the x
        for(int j = 0; j< image->width; j++){
            if(image->pixels[i][j][RED] + image->pixels[i][j][GREEN] + image->pixels[i][j][BLUE] > 381){
                array[i][j] = 1;
            }
            else{
                array[i][j] = 0;
            }
        }
    }
}

/*
    // Allocate columns
    bmp.pixels = malloc(header->height * sizeof(unsigned char **));
    for (int i = 0; i < header->height; i++) {

        // Allocate rows
        bmp.pixels[i] = malloc(header->width * sizeof(unsigned char *));
        assert_file_format(bmp.pixels[i] != NULL);

        for (int j = 0; j < header->width; j++) {

            // Allocate pixels
            bmp.pixels[i][j] = malloc(3 * sizeof(unsigned char)); 
            assert_file_format(bmp.pixels[i][j] != NULL);
        }
    }

void assert_file_format(bool condition) {
    if (!condition) {
        fprintf(stderr, "File format error\n");
        exit(1);
    }
}
    */

void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        fprintf(stderr, "Memory format allocation error\n");
        exit(1);
    }
}
/*////// Main Mode Functions \\\\\\*/

void template_mode(void){

}

void list_mode(void){

}

void connection_mode(void){
    
}