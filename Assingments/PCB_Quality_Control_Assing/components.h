#ifndef COMPONENTS_H
#define COMPONENTS_H

#define INITIAL_LIST_CAPACITY 10
// Finds components on the board by template matching ('l' mode).

#include "image.h"
#include "templates.h"

// One found component
typedef struct {
    int row;
    int col;
    int template_index;     // the "type" in the output
} Template_Location;

// The list of all found components (grows as needed)
typedef struct {
    Template_Location *items;   // array of found components
    int num_found;              // how many are stored so far
    int capacity;               // how many fit before it has to grow
} Template_Location_List;

void increase_template_location_memory(Template_Location_List *temp_list, int new_capacity);
int check_template_match(Image_Struct *image, Template_Library *templates, int template_index, int row, int col);
void template_search(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list);
void print_found_templates(Template_Location_List *temp_list);
void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list);

#endif