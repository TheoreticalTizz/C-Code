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

}

void check_threshold(void){

}

/*////// Main Mode Functions \\\\\\*/

void template_mode(void){

}

void list_mode(void){

}

void connection_mode(void){
    
}