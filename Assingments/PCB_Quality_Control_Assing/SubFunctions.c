#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bitmap.h"

#include "SubFunctions.h"







/*////// Functions Prototyping \\\\\\*/

void load_image(char *location, Image_Struct *image_out){
    Bmp image = read_bmp(location);
    unsigned char ** array = load_array(&image);
    fill_array(&image, array);
    image_out->height = image.height;
    image_out->width = image.width;
    image_out->image_array = array;
    free_bmp(image);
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

void fill_array(Bmp *image, unsigned char ** array){//start at bottom left is RED + GREEN + BLUE > 381
    //itterate through the y
    for(unsigned int i =0; i< image->height; i++){
        //itterarte through the x
        for(unsigned int j = 0; j< image->width; j++){
            if(image->pixels[i][j][RED] + image->pixels[i][j][GREEN] + image->pixels[i][j][BLUE] > 381){
                array[i][j] = 1;
            }
            else{
                array[i][j] = 0;
            }
        }
    }
}


void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        fprintf(stderr, "Memory format allocation error\n");
        exit(1);
    }
}


void free_image(Image_Struct *image){
    for(unsigned int i = 0; i < image->height; i++){
        free(image->image_array[i]);
    }
    free(image->image_array);
    image->image_array = NULL;
}

void allocate_templates(Template_Library *templates, int num_templates){
    templates->num_templates = num_templates;
    templates->bytes = malloc(num_templates * 128 * sizeof(unsigned char));
    malloc_memory_check(templates->bytes);
}

void free_templates(Template_Library *templates){
    free(templates->bytes);
    templates->bytes = NULL;
    templates->num_templates = 0;
}

void read_templates(Template_Library *templates, char *filename){
    FILE *file = fopen(filename, "rb");
    if(file == NULL){
        fprintf(stderr, "Can't load template file\n");
        exit(1);
    }
    fread(&templates->num_templates, sizeof(unsigned char), 1, file);
    allocate_templates(templates, templates->num_templates);
    fread(templates->bytes, sizeof(unsigned char), templates->num_templates * 128, file);
    fclose(file);
}


void print_template(Template_Library *templates, int index){
    unsigned char *template = templates->bytes + (index * 128);
    printf("Template data:\n");
    // loop the y-axis
    for(int i = 31; i >= 0; i--){
        // Loop the x-axis
        for(int j = 0; j < 4; j++){
            //loop 8 bit pixle
            for(int k = 0; k < 8; k++){
                unsigned char bit = (template[i * 4 + j] >> (7 - k)) & 1;
                printf("%c", bit ? '1' : ' ');
            }
        }
        printf("\n");
    }
}
/*////// Main Mode Functions \\\\\\*/

void template_mode(Template_Library *templates, int template_index){
    //check if the template index is valid
    if(template_index < 0 || template_index >= templates->num_templates){
        fprintf(stderr, "Template index out of range\n");
        return;
    }
    




    //print function
    print_template(templates, template_index);
    return;
}

void list_mode(Image_Struct *image){

}

void connection_mode(Image_Struct *image){
    
}