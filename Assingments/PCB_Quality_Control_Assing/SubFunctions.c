#include <stdio.h>
#include "bitmap.h"

//Function Call
void load_image(char *location);
void check_threshold(void);
void template_mode(void);
void list_mode(void);
void connection_mode(void);

int main_test(int argc, char *argv[]) 
{
    if (argc != 4){
        printf("Invalid arguements!\n");
        return 1;

    }

    
    // Mode //
    if(strlen(argv[1]) != 1){
        printf("Invalid mode selected!\n");
    }
    switch (argv[1][0]) {
    case 't':

        // template mode
        break;
    case 'l':
        // load image
    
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

void load_image(char *location){
    Bmp image = read_bmp(location);
    *array = load_array(&image);
}

void check_threshold(void){

}

int load_array(Bmp *image){
    unsigned char ** grid = malloc(image->height * sizeof(unsigned char *));
    for(int i = 0; i < image->height; i++){
        grid[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(grid[i]);
    }
    return grid;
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

void malloc_memory_check(unsigned char pointer){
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