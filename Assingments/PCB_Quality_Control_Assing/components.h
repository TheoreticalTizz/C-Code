#ifndef COMPONENTS_H
#define COMPONENTS_H

// Finds components on the board by template matching ('l' mode).

#include "image.h"
#include "templates.h"

#define INITIAL_LIST_CAPACITY 10   // starting size of the component list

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

// Start an empty component list.
void init_component_list(Template_Location_List *list);
// Free a list made by init_component_list.
void free_component_list(Template_Location_List *list);
// Find every component in the image (results sorted by row, then column).
void template_search(Image_Struct *image, Template_Library *templates, Template_Location_List *components);
// Print "Found N components:" and one line per component.
void print_found_templates(Template_Location_List *components);
// 'l' mode: search and print. Caller frees the list.
void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *components);
#endif