#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bitmap.h"

#include "SubFunctions.h"







/*////// Functions Prototyping \\\\\\*/



void check_threshold(void){

}






void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        printf("Memory format allocation error\n");
        exit(1);
    }
}





/*void increase_template_memory(Template_Library *templates, int new_num_templates){
    unsigned char *new_bytes = malloc(new_num_templates * 128 * sizeof(unsigned char));
    malloc_memory_check(new_bytes);
    memcpy(new_bytes, templates->bytes, templates->num_templates * 128 * sizeof(unsigned char));
    free(templates->bytes);
    templates->bytes = new_bytes;
    templates->num_templates = new_num_templates;
}*/





/*////// Main Mode Functions \\\\\\*/

int template_mode(Template_Library *templates, int template_index){
 



    //print function
    print_template(templates, template_index);
    return 0;
}

void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list){
    
    temp_list->items = NULL;
    temp_list->num_found = 0;
    temp_list->capacity = 0;
    increase_template_location_memory(temp_list, 10); // Initialize with capacity for 10 items
    template_search(image, templates, temp_list);
    print_found_templates(temp_list);
}

