#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "components.h"
#include "memory.h"

// Increase the capacity of the list to new_capacity, preserving the existing items.
static void increase_template_location_memory(Template_Location_List *components, int new_capacity){
    Template_Location *new_items = malloc(new_capacity * sizeof(Template_Location));
    malloc_memory_check(new_items);
    memcpy(new_items, components->items, components->num_found * sizeof(Template_Location));
    free(components->items);
    components->items = new_items;
    components->capacity = new_capacity;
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

// 1 if the template matches the image exactly with its bottom-left corner at (row, col), else 0.
static int check_template_match(Image_Struct *image, Template_Library *templates, int template_index, int row, int col){
    for(int r = 0; r < COMPONENT_SIZE; r++){
        for(int c = 0; c < COMPONENT_SIZE; c++){
            if(get_template_bit(templates, template_index, r, c) != image->image_array[row + r][col + c]){
                return 0; // stop at the first mismatch
            }
        }
    }
    return 1;
}

// Slide every template over every position in the image and record each match.
// Rows go bottom to top and columns left to right, so the list comes out
// already sorted the way the output needs.
void template_search(Image_Struct *image, Template_Library *templates, Template_Location_List *components){
    int last_row = (int)image->height - COMPONENT_SIZE;
    int last_col = (int)image->width - COMPONENT_SIZE;

    for(int row = 0; row <= last_row; row++){
        for(int col = 0; col <= last_col; col++){
            for(int t = 0; t < templates->num_templates; t++){
                if(check_template_match(image, templates, t, row, col)){
                    add_component(components, t, row, col);
                }
            }
        }
    }
}

// Print "Found N components:" then one line per component.
void print_found_templates(Template_Location_List *components){
    printf("Found %d components:\n", components->num_found);
    // one line per component
    for(int i = 0; i < components->num_found; i++){
        printf("type: %d, row: %d, column: %d\n", components->items[i].template_index, components->items[i].row, components->items[i].col);
    }
}

/*////// Main Mode Function \\\\\\*/

// 'l' mode: find all components and print them.
// The caller frees the list with free_component_list (connection mode reuses it).
void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *components){
    init_component_list(components);
    template_search(image, templates, components);
    print_found_templates(components);
}