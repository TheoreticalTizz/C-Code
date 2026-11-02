#include <stdio.h>
#include <string.h>
#include "bitmap.h"
#include "SubFunctions.h"

int main(int argc, char *argv[]) 
{
    if (argc != 4){
        printf("Invalid arguements!\n");
        return 1;

    }
    Image_Struct image;
    Template_Library templates;
    
    // Mode //
    if(strlen(argv[1]) != 1){
        printf("Invalid mode selected!\n");
        return 1;
    }
    switch (argv[1][0]) {
    case 't':
        // read template file
        int template_index = strtol(argv[3], NULL, 10); // Convert the template index to an integer
        read_templates(&templates, argv[2]);
        
        // template mode
        template_mode(&templates, template_index);
        
        break;
    case 'l':
        // load image
        
        load_image(argv[3], &image);
    
        // list mode



        // free image
        break;
    case 'c':
        // load image
        load_image(argv[3], &image);
        // connections mode


        // free image
        break;
    default:                            // any other single char, e.g. "x"
        printf("Invalid mode selected!\n");
        return 1;
    }
    free_templates(&templates);
    free_image(&image);
    return 0;
}