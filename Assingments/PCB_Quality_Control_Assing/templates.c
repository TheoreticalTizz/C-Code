#include <stdio.h>
#include <stdlib.h>
#include "templates.h"
#include "memory.h"
#include "image.h"

void allocate_templates(Template_Library *templates, int num_templates){
    templates->num_templates = num_templates;
    templates->bytes = malloc(templates->num_templates * 128 * sizeof(unsigned char));
    malloc_memory_check(templates->bytes);
}

void free_templates(Template_Library *templates){
    free(templates->bytes);
    templates->bytes = NULL;
    templates->num_templates = 0;
}

int read_templates(Template_Library *templates, char *filename){
    FILE *file = fopen(filename, "rb");
    if(file == NULL){
        return 1;
    }
    unsigned char count;    // exactly 1 byte, no leftover space

    if (fread(&count, sizeof(unsigned char), 1, file) != 1) {
        // couldn't even read 1 byte → empty file → close it, return fail
        fclose(file);
        return 1;
    }
    templates->num_templates = count;
    size_t expected = (size_t)templates->num_templates * 128; // type size_t, variable "expected"
    allocate_templates(templates, templates->num_templates);
    if(fread(templates->bytes, sizeof(unsigned char), expected, file) != expected){
        free_templates(templates);
        fclose(file);
        return 1;
    }
    fclose(file);
    return 0;
}

// Return the bit (0 or 1) at (row, col) of template number index.
int get_template_bit(Template_Library *templates, int index, int row, int col){
    unsigned char *template = templates->bytes + index * TEMPLATE_BYTES;
    return (template[row * BYTES_PER_ROW + col / BITS_PER_BYTE] >> (BITS_PER_BYTE - 1 - col % BITS_PER_BYTE)) & 1;
}


void print_template(Template_Library *templates, int index){
    printf("Template data:\n");
    for(int row = COMPONENT_SIZE - 1; row >= 0; row--){      // top row first
        for(int col = 0; col < COMPONENT_SIZE; col++){
            printf("%c", get_template_bit(templates, index, row, col) ? '1' : ' ');
        }
        printf("\n");
    }
}

static int check_template_match(Image_Struct *image, Template_Library *templates, int template_index, int row, int col){
    for(int r = 0; r < COMPONENT_SIZE; r++){
        for(int c = 0; c < COMPONENT_SIZE; c++){
            if(get_template_bit(templates, template_index, r, c) != image->image_array[row + r][col + c]){
                return 0; // Not a match
            }
        }
    }
    return 1; // Match found
}

/*////// Main Mode Functions \\\\\\*/

int template_mode(Template_Library *templates, int template_index){
 



    //print function
    print_template(templates, template_index);
    return 0;
}