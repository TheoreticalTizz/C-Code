#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bitmap.h"

#include "SubFunctions.h"







/*////// Functions Prototyping \\\\\\*/

void load_image(char *location, Image_Struct *image_out){
    Bmp image = read_bmp(location);
    unsigned char ** array = load_array(&image);
    fill_array(&image, array);
    image_out->height = image.height;
    image_out->width = image.width;
    image_out->image_array = array;
    free_bmp(image);
}

void check_threshold(void){

}

unsigned char ** load_array(Bmp *image){
    unsigned char ** grid = malloc(image->height * sizeof(unsigned char *));
    malloc_memory_check(grid);
    for(unsigned int i = 0; i < image->height; i++){
        grid[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(grid[i]);
    }
    return grid;
}

void fill_array(Bmp *image, unsigned char ** array){//start at bottom left is RED + GREEN + BLUE > 381
    //itterate through the y
    for(unsigned int i =0; i< image->height; i++){
        //itterarte through the x
        for(unsigned int j = 0; j< image->width; j++){
            if(image->pixels[i][j][RED] + image->pixels[i][j][GREEN] + image->pixels[i][j][BLUE] > COLOUR_THRESHOLD){
                array[i][j] = 1;
            }
            else{
                array[i][j] = 0;
            }
        }
    }
}


void malloc_memory_check(void *pointer){
    if(pointer == NULL){
        printf("Memory format allocation error\n");
        exit(1);
    }
}


void free_image(Image_Struct *image){
    for(unsigned int i = 0; i < image->height; i++){
        free(image->image_array[i]);
    }
    free(image->image_array);
    image->image_array = NULL;
}

void allocate_templates(Template_Library *templates, int num_templates){
    templates->num_templates = num_templates;
    templates->bytes = malloc(templates->num_templates * 128 * sizeof(unsigned char));
    malloc_memory_check(templates->bytes);
}

void free_templates(Template_Library *templates){
    free(templates->bytes);
    templates->bytes = NULL;
    templates->num_templates = 0;
}

int read_templates(Template_Library *templates, char *filename){
    FILE *file = fopen(filename, "rb");
    if(file == NULL){
        return 1;
    }
    unsigned char count;    // exactly 1 byte, no leftover space

    if (fread(&count, sizeof(unsigned char), 1, file) != 1) {
        // couldn't even read 1 byte → empty file → close it, return fail
        fclose(file);
        return 1;
    }
    templates->num_templates = count;
    size_t expected = (size_t)templates->num_templates * 128; // type size_t, variable "expected"
    allocate_templates(templates, templates->num_templates);
    if(fread(templates->bytes, sizeof(unsigned char), expected, file) != expected){
        free_templates(templates);
        fclose(file);
        return 1;
    }
    fclose(file);
    return 0;
}


void print_template(Template_Library *templates, int index){
    unsigned char *template = templates->bytes + (index * 128);
    printf("Template data:\n");
    // loop the y-axis
    for(int i = COMPONENT_SIZE - 1; i >= 0; i--){
        // Loop the x-axis
        for(int j = 0; j < COMPONENT_SIZE / 8; j++){
            //loop 8 bit pixle
            for(int k = 0; k < 8; k++){
                unsigned char bit = (template[i * (COMPONENT_SIZE / 8) + j] >> (7 - k)) & 1;
                printf("%c", bit ? '1' : ' ');
            }
        }
        printf("\n");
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

void block_component(Image_Struct *image, Template_Location *location){
    //loop row from 0 to 32
    for(int i = 0; i <= COMPONENT_SIZE - 1; i++){
        //loop col from 0 to (width - 32)
        for(int j = 0; j <= COMPONENT_SIZE - 1; j++){
            image->image_array[location->row + i][location->col + j] = PIXEL_BLOCKED;
        }
    }
}

void neighbour_check(Image_Struct *image, Flood_Fill_Queue *flood_fill, int row, int col){
    //check if the pixel is within the image bounds
    if(bound_check(image, row, col)){
        return;
    }
    //check if the pixel is already visited or blocked
    if(flood_fill->visited[row][col] || image->image_array[row][col] != PIXEL_ON){
        return;
    }
    //mark the pixel as visited
    flood_fill->visited[row][col] = 1;
    //add the pixel to the queue
    flood_fill->queue[flood_fill->rear].row = row;
    flood_fill->queue[flood_fill->rear].col = col;
    flood_fill->rear++;
}

int bound_check(Image_Struct *image, int row, int col){
    if(row < 0 || row >= (int)image->height || col < 0 || col >= (int)image->width){
        return 1; // Out of bounds
    }
    return 0; // In bounds
}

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

void connection_mode(Image_Struct *image, Template_Library *templates){
    //Template search
    Template_Location_List temp_list;
    list_mode(image, templates, &temp_list);
    //Set up the flood fill: allocate visited and the queue once.
    Flood_Fill_Queue flood_fill;
    flood_fill.visited = malloc(image->height * sizeof(unsigned char *));
    malloc_memory_check(flood_fill.visited);
    for(unsigned int i = 0; i < image->height; i++){
        flood_fill.visited[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(flood_fill.visited[i]);
    }
    flood_fill.queue = malloc(image->height * image->width * sizeof(Pixel_Position));
    malloc_memory_check(flood_fill.queue);
    
    //Block the boxes: mark every pixel inside every box as PIXEL_BLOCKED in image_array.
    for(int i = 0; i < temp_list.num_found; i++){
        block_component(image, &temp_list.items[i]);
    }
    
    //For each component A:
    for(int a = 0; a < temp_list.num_found; a++){
        //A) clear visited (all 0), and set front = back = 0
        for(unsigned int i = 0; i < image->height; i++){
            memset(flood_fill.visited[i], 0, image->width * sizeof(unsigned char));
        }
        flood_fill.front = 0;
        flood_fill.rear = 0;
        //B) add every PIXEL_ON pixel in A’s touching ring to the queue, marking each visited
        //loop through the touching ring of component A
        for(int k = 0; k < COMPONENT_SIZE; k++){
            //top row
            neighbour_check(image, &flood_fill, temp_list.items[a].row + COMPONENT_SIZE, temp_list.items[a].col + k);
            //bottom row
            neighbour_check(image, &flood_fill, temp_list.items[a].row - 1,  temp_list.items[a].col + k);
            //left column
            neighbour_check(image, &flood_fill, temp_list.items[a].row + k, temp_list.items[a].col - 1);
            //right column
            neighbour_check(image, &flood_fill, temp_list.items[a].row + k, temp_list.items[a].col + COMPONENT_SIZE);
        }
        //C) run the queue loop
        while(flood_fill.front < flood_fill.rear){
            int current_row = flood_fill.queue[flood_fill.front].row;
            int current_col = flood_fill.queue[flood_fill.front].col;
            flood_fill.front++;
            //check the 4 neighbors
            neighbour_check(image, &flood_fill, current_row - 1, current_col); //up
            neighbour_check(image, &flood_fill, current_row + 1, current_col); //down
            neighbour_check(image, &flood_fill, current_row, current_col - 1); //left
            neighbour_check(image, &flood_fill, current_row, current_col + 1); //right
        }
        //D) for each other component B, check whether any pixel in B’s touching ring is visited. If so, mark A–B as connected
        int connected_components[temp_list.num_found]; //filled with zeroes
        memset(connected_components, 0, sizeof(connected_components));
        for(int c = 0; c < temp_list.num_found; c++){
            if(c == a){
                continue; //skip the same component
            }
            int connected = 0;
            for(int k = 0; k < 32; k++){
                //top row
                if(!bound_check(image, temp_list.items[c].row + COMPONENT_SIZE, temp_list.items[c].col + k) && flood_fill.visited[temp_list.items[c].row + COMPONENT_SIZE][temp_list.items[c].col + k]){
                    connected = 1;
                    break;
                }
                //bottom row
                if(!bound_check(image, temp_list.items[c].row - 1, temp_list.items[c].col + k) && flood_fill.visited[temp_list.items[c].row - 1][temp_list.items[c].col + k]){
                    connected = 1;
                    break;
                }
                //left column
                if(!bound_check(image, temp_list.items[c].row + k, temp_list.items[c].col - 1) && flood_fill.visited[temp_list.items[c].row + k][temp_list.items[c].col - 1]){
                    connected = 1;
                    break;
                }
                //right column
                if(!bound_check(image, temp_list.items[c].row + k, temp_list.items[c].col + COMPONENT_SIZE) && flood_fill.visited[temp_list.items[c].row + k][temp_list.items[c].col + COMPONENT_SIZE]){
                    connected = 1;
                    break;
                }
            }
            if(connected){
                connected_components[c] = 1;
            }
        }
        int found_connection = 0;
        printf("Component %d connected to", a);
        for(int c = 0; c < temp_list.num_found; c++){
            if(connected_components[c]){
                printf(" %d", c);
                found_connection = 1;
            }
        }
        if(!found_connection){
            printf(" nothing");
        }
        printf("\n");
    }



    //Free the flood fill memory
    free(flood_fill.queue);
    for(unsigned int i = 0; i < image->height; i++){
        free(flood_fill.visited[i]);
    }
    free(flood_fill.visited);
    free(temp_list.items);
}