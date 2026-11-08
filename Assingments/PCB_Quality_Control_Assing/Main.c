#include <stdio.h>
#include <string.h>
#include <stdlib.h>


#include "templates.h"
#include "image.h"
#include "components.h"
#include "connections.h"


int main(int argc, char *argv[]) 
{   // return ONE when failed or Error occured.
    if (argc != 4){
        printf("Invalid arguements!\n");
        return 1;

    }

    // Mode //
    if(strlen(argv[1]) != 1 || (argv[1][0] != 't' && argv[1][0] != 'l' && argv[1][0] != 'c')){
        printf("Invalid mode selected!\n");
        return 1;
    }

    Image_Struct image;
    Template_Library templates;
    if (read_templates(&templates, argv[2])) {
        printf("Can't load template file\n");

        return 1;
    }

    switch (argv[1][0]) {
    case 't':{
        // read template file
        char *end;
        long template_index = strtol(argv[3], &end, 10); // Convert the template index to an integer
        if (*end != '\0' || end == argv[3]){
            // leftover character, OR nothing was read at all → invalid input
            printf("Template index out of range\n");
            free_templates(&templates);
            return 1;
        }
        
        if(template_index < 0 || template_index >= templates.num_templates){
            printf("Template index out of range\n");
            free_templates(&templates);
            return 1;
        }
        //convert long to int
        int template_index_int = (int)template_index;
        // template mode
        template_mode(&templates, template_index_int);
        
        break;
    }
    case 'l':{
        Template_Location_List temp_list;
        // load image
        
        allocate_grid(argv[3], &image);
    
        // list mode
        list_mode(&image, &templates, &temp_list);


        // free image
        free(temp_list.items); // Free the allocated memory
        free_grid(image->image_array, image->height); // Free the allocated grid
        break;
    }
    case 'c':{
        // load image
        allocate_grid(argv[3], &image);
        // connections mode
        connection_mode(&image, &templates);

        // free image
        free_grid(image->image_array, image->height); // Free the allocated grid
        break;
    }
    default:                           // Safety Net incase.
        free_templates(&templates);
        return 1;
    }
    free_templates(&templates);
    return 0;
}