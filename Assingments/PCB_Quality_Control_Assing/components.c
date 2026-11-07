#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "components.h"
#include "memory.h"



void increase_template_location_memory(Template_Location_List *temp_list, int new_capacity){
    Template_Location *new_items = malloc(new_capacity * sizeof(Template_Location)); //Double the capacity
    malloc_memory_check(new_items);
    memcpy(new_items, temp_list->items, temp_list->num_found * sizeof(Template_Location));
    free(temp_list->items);
    temp_list->items = new_items;
    temp_list->capacity = new_capacity;
}

int check_template_match(Image_Struct *image, Template_Library *templates, int template_index, int row, int col){
    unsigned char *template = templates->bytes + (template_index * (COMPONENT_SIZE * COMPONENT_SIZE / 8)); // Each template is 128 bytes (32x32 bits)
    for(int i = 0; i < COMPONENT_SIZE; i++){
        for(int j = 0; j < COMPONENT_SIZE; j++){
            unsigned char bit = (template[i * 4 + j / 8] >> (7 - (j % 8))) & 1;
            if(bit != image->image_array[row + i][col + j]){
                return 0; // Not a match
            }
        }
    }
    return 1; // Match found
}

void template_search(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list){
    //loop row from 0 to (height - 32):
    for(int i = 0; i <= (int)(image->height - COMPONENT_SIZE); i++){
        //loop col from 0 to (width - 32)
        for(int j = 0; j <= (int)(image->width - COMPONENT_SIZE); j++){
            //loop through templates t from 0 to N-1:
            for(int t = 0; t < templates->num_templates; t++){
                //check if the template matches
                if(check_template_match(image, templates, t, i, j)){
                    //add memory to store the location of the template
                    if(temp_list->num_found >= temp_list->capacity){
                        increase_template_location_memory(temp_list, temp_list->capacity * 2);
                    }
                    temp_list->items[temp_list->num_found].row = i;
                    temp_list->items[temp_list->num_found].col = j;
                    temp_list->items[temp_list->num_found].template_index = t;
                    temp_list->num_found++;
                }
            }
        }
    }
}

void print_found_templates(Template_Location_List *temp_list){
    printf("Found %d components:\n", temp_list->num_found);
    //loop through all templates
    for(int i = 0; i < temp_list->num_found; i++){
        printf("type: %d, row: %d, column: %d\n", temp_list->items[i].template_index, temp_list->items[i].row, temp_list->items[i].col);
    }
}

/*////// Main Mode Functions \\\\\\*/

void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list){
    
    temp_list->items = NULL;
    temp_list->num_found = 0;
    temp_list->capacity = 0;
    increase_template_location_memory(temp_list, 10); // Initialize with capacity for 10 items
    template_search(image, templates, temp_list);
    print_found_templates(temp_list);
}