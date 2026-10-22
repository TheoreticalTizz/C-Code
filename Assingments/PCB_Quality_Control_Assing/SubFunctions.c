#include <stdio.h>
#include "bitmap.h"



int main_test(int argc, char *argv[]) 
{
    if (argc != 4){
        printf("Invalid arguements!");
        return 0;

    }
    // Mode //
    if(sizeof(argv[1])/sizeof(char) == 1){
        if (argv[1] == "t"){

    }
    else if(argv[1] == "l"){

    }
    else if(argv[1] == "c"){

    }
    else{
        printf("Invalid mode selected!");
        return 0;
    }
    }
    
    return 0;
}


/*////// Functions Prototyping \\\\\\*/

void load_image(void){

}

void check_threshold(void){

}
