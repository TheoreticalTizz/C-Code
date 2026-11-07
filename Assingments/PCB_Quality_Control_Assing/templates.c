#include <stdio.h>
#include <stdlib.h>
#include "templates.h"
#include "memory.h"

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


void print_template(Template_Library *templates, int index){
    unsigned char *template = templates->bytes + (index * 128);
    printf("Template data:\n");
    // loop the y-axis
    for(int i = COMPONENT_SIZE - 1; i >= 0; i--){
        // Loop the x-axis
        for(int j = 0; j < COMPONENT_SIZE / 8; j++){
            //loop 8 bit pixle
            for(int k = 0; k < 8; k++){
                unsigned char bit = (template[i * (COMPONENT_SIZE / 8) + j] >> (7 - k)) & 1;
                printf("%c", bit ? '1' : ' ');
            }
        }
        printf("\n");
    }
}


/*////// Main Mode Functions \\\\\\*/

int template_mode(Template_Library *templates, int template_index){
 



    //print function
    print_template(templates, template_index);
    return 0;
}