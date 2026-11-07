#ifndef SUBFUNCTIONS_H
#define SUBFUNCTIONS_H

#include "bitmap.h"

#define PIXEL_OFF     0
#define PIXEL_ON      1
#define PIXEL_BLOCKED 2   // inside a component box
#define COMPONENT_SIZE 32
#define COLOUR_THRESHOLD 381

//Thresholded image: image_array[row][col] is 1 (bright) or 0 (dark)
typedef struct {
    unsigned int height;
    unsigned int width;
    unsigned char** image_array;
} Image_Struct;

typedef struct {
    int num_templates; //number of templates
    unsigned char *bytes; //pointer to the template bytes N x 128 bytes
} Template_Library;

// ONE found component
typedef struct {
    int row;
    int col;
    int template_index;      // the "type" in the output
} Template_Location;

// The LIST of all found components
typedef struct {
    Template_Location *items;   // pointer to an array of Template_Location
    int num_found;              // how many are stored so far
    int capacity;               // how many fit before it has to grow
} Template_Location_List;

typedef struct{
    int row;
    int col;
}Pixel_Position;

typedef struct{
    unsigned char **visited; //2D array of visited pixels
    Pixel_Position *queue; //1D array of pixels to be visited
    Pixel_Position *component_checked; //pointer to the front of the queue
    int front; //front of the queue
    int rear; //rear of the queue
}Flood_Fill_Queue;


//Function Call
void load_image(char *location, Image_Struct *image_out);
void check_threshold(void);
int template_mode(Template_Library *templates, int template_index);
void list_mode(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list);
void connection_mode(Image_Struct *image, Template_Library *templates);
unsigned char ** load_array(Bmp *image);
void malloc_memory_check(void *pointer);
void fill_array(Bmp *image, unsigned char ** array);
void free_image(Image_Struct *image);
void allocate_templates(Template_Library *templates, int num_templates);
void free_templates(Template_Library *templates);
int read_templates(Template_Library *templates, char *filename);
void print_template(Template_Library *templates, int index);
void increase_template_location_memory(Template_Location_List *temp_list, int new_capacity);
void template_search(Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list);
void print_found_templates(Template_Location_List *temp_list);
int check_template_match(Image_Struct *image, Template_Library *templates, int template_index, int row, int col);
void block_component(Image_Struct *image, Template_Location *component);
void neighbour_check(Image_Struct *image, Flood_Fill_Queue *flood_fill, int row, int col);
int bound_check(Image_Struct *image, int row, int col);
#endif