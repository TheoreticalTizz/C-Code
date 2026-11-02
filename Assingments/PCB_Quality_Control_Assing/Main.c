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

    
    // Mode //
    if(strlen(argv[1]) != 1){
        printf("Invalid mode selected!\n");
        return 1;
    }
    switch (argv[1][0]) {
    case 't':
        // read template file
        Template_Library templates;
        read_templates(&templates, argv[2]);
        
        // template mode
        template_mode(&templates, argv[3]);
        break;
    case 'l':
        // load image
        Image_Struct image;
        load_image(argv[3], &image);
    
        // list mode



        // free image
        free_image(&image);
        break;
    case 'c':
        // load image
        Image_Struct image;
        load_image(argv[3], &image);
        // connections mode


        // free image
        free_image(&image);
        break;
    default:                            // any other single char, e.g. "x"
        printf("Invalid mode selected!\n");
        return 1;
    }
    return 0;
}