#include <stdio.h>
#include <string.h>

#include "templates.h"
#include "image.h"
#include "components.h"
#include "connections.h"

#define EXPECTED_ARGS 4   // program name + mode + template file + index/image

// 1 if mode is exactly one of "t", "l" or "c", else 0.
static int is_valid_mode(const char *mode){
    return strlen(mode) == 1 && (mode[0] == 't' || mode[0] == 'l' || mode[0] == 'c');
}

// Returns 0 on success, 1 on any error.
int main(int argc, char *argv[]){
    if(argc != EXPECTED_ARGS){
        printf("Invalid arguements!\n");   // spelling as required by the spec
        return 1;
    }

    if(!is_valid_mode(argv[1])){
        printf("Invalid mode selected!\n");
        return 1;
    }

    Template_Library templates;
    if(read_templates(&templates, argv[2])){
        printf("Can't load template file\n");
        return 1;
    }

    Image_Struct image;

    switch(argv[1][0]){
    case 't':{
        int template_index = parse_template_index(argv[3], templates.num_templates);
        if(template_index < 0){
            printf("Template index out of range\n");
            free_templates(&templates);
            return 1;
        }
        template_mode(&templates, template_index);
        break;
    }
    case 'l':{
        Template_Location_List components;
        load_image(argv[3], &image);
        list_mode(&image, &templates, &components);
        free_component_list(&components);
        free_image(&image);
        break;
    }
    case 'c':{
        load_image(argv[3], &image);
        connection_mode(&image, &templates);
        free_image(&image);
        break;
    }
    default:   // can't happen: is_valid_mode already checked the mode
        free_templates(&templates);
        return 1;
    }

    free_templates(&templates);
    return 0;
}