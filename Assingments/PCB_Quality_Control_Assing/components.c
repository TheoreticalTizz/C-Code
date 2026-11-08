#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "components.h"
#include "memory.h"


// Add one found component to the end of the list, growing it if full.
static void add_component(Template_Location_List *list, int template_index, int row, int col){
    if(list->num_found >= list->capacity){
        increase_template_location_memory(list, list->capacity * 2);
    }
    list->items[list->num_found].row = row;
    list->items[list->num_found].col = col;
    list->items[list->num_found].template_index = template_index;
    list->num_found++;
}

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
                    add_component(temp_list, t, i, j);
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

// Start an empty list with room for INITIAL_LIST_CAPACITY components.
void init_component_list(Template_Location_List *list){
    list->items = NULL;
    list->num_found = 0;
    list->capacity = 0;
    increase_template_location_memory(list, INITIAL_LIST_CAPACITY);
}

// Free the list made by init_component_list.
void free_component_list(Template_Location_List *list){
    free(list->items);
    list->items = NULL;
    list->num_found = 0;
}

/*////// Main Mode Functions \\\\\\*/

void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list){
    
    init_component_list(temp_list);
    template_search(image, templates, temp_list);
    print_found_templates(temp_list);
}