#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "connections.h"
#include "memory.h"
#include "image.h"

//Checks the pixel is within the image bounds.
static int is_out_of_bounds(const Image_Struct *image, int row, int col){
    if(row < 0 || row >= (int)image->height || col < 0 || col >= (int)image->width){
        return 1; // Out of bounds
    }
    return 0; // In bounds
}

// 1 if (row, col) is on the image AND was reached by the flood fill, else 0.
static int is_visited(const Image_Struct *image, const Flood_Fill_Queue *flood_fill, int row, int col){
    return !is_out_of_bounds(image, row, col) && flood_fill->visited[row][col];
}

//Checks neighbour pixel and adds it to the queue.
static void neighbour_check(Image_Struct *image, Flood_Fill_Queue *flood_fill, int row, int col){
    //check if the pixel is within the image bounds
    if(is_out_of_bounds(image, row, col)){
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

// Mark the component's 32 x 32 box as blocked
static void block_component(Image_Struct *image, Template_Location *location){
    // mark the component's 32 x 32 box as blocked
    //row
    for(int i = 0; i < COMPONENT_SIZE; i++){
        //col
        for(int j = 0; j < COMPONENT_SIZE; j++){
            image->image_array[location->row + i][location->col + j] = PIXEL_BLOCKED;
        }
    }
}

// Allocate memory for the flood fill's visited array and queue
static void allocate_flood_fill(Flood_Fill_Queue *flood_fill, Image_Struct *image){
    flood_fill->visited = malloc(image->height * sizeof(unsigned char *));
    malloc_memory_check(flood_fill->visited);
    for(unsigned int i = 0; i < image->height; i++){
        flood_fill->visited[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(flood_fill->visited[i]);
    }
    flood_fill->queue = malloc(image->height * image->width * sizeof(Pixel_Position));
    malloc_memory_check(flood_fill->queue);
    flood_fill->front = 0;
    flood_fill->rear = 0;
}

// Free the flood fill's visited array and queue
static void free_flood_fill(Flood_Fill_Queue *flood_fill, Image_Struct *image){
    free(flood_fill->queue);
    for(unsigned int i = 0; i < image->height; i++){
        free(flood_fill->visited[i]);
    }
    free_grid(flood_fill->visited, image->height);
}

// Reset the flood fill's visited array and queue to empty
static void reset_flood_fill(Flood_Fill_Queue *flood_fill, Image_Struct *image){
    for(unsigned int i = 0; i < image->height; i++){
        memset(flood_fill->visited[i], 0, image->width * sizeof(unsigned char));
    }
    flood_fill->front = 0;
    flood_fill->rear = 0;
}

// Flood fill from the component's box to mark all connected wire pixels as visited
static void fill_from_component(Image_Struct *image, Flood_Fill_Queue *flood_fill, Template_Location *component){
    reset_flood_fill(flood_fill, image);

    // start from every wire pixel touching the component's box
    for(int k = 0; k < COMPONENT_SIZE; k++){
        neighbour_check(image, flood_fill, component->row + COMPONENT_SIZE, component->col + k);
        neighbour_check(image, flood_fill, component->row - 1, component->col + k);
        neighbour_check(image, flood_fill, component->row + k, component->col - 1);
        neighbour_check(image, flood_fill, component->row + k, component->col + COMPONENT_SIZE);
    }

    // spread to every connected wire pixel
    while(flood_fill->front < flood_fill->rear){
        int current_row = flood_fill->queue[flood_fill->front].row;
        int current_col = flood_fill->queue[flood_fill->front].col;
        flood_fill->front++;
        //check the 4 neighbours
        neighbour_check(image, flood_fill, current_row - 1, current_col); //down
        neighbour_check(image, flood_fill, current_row + 1, current_col); //up
        neighbour_check(image, flood_fill, current_row, current_col - 1); //left
        neighbour_check(image, flood_fill, current_row, current_col + 1); //right
    }
}


// 1 if any pixel in the ring around the component was reached, else 0.
static int touches_visited(const Image_Struct *image, const Flood_Fill_Queue *flood_fill, const Template_Location *component){
    for(int k = 0; k < COMPONENT_SIZE; k++){
        if(is_visited(image, flood_fill, component->row + COMPONENT_SIZE, component->col + k)) return 1;  // above
        if(is_visited(image, flood_fill, component->row - 1,              component->col + k)) return 1;  // below
        if(is_visited(image, flood_fill, component->row + k, component->col - 1))              return 1;  // left
        if(is_visited(image, flood_fill, component->row + k, component->col + COMPONENT_SIZE)) return 1;  // right
    }
    return 0;
}

// Print "Component a connected to ..." (or "nothing") from the connected[] row.
static void print_connections(int a, const int *connected, int count){
    // Ed's expected output has a space after "connected to" and after each number
    printf("Component %d connected to ", a);
    for(int c = 0; c < count; c++){
        if(connected[c]){
            printf("%d ", c);
        }
    }
    if(!memchr(connected, 1, count * sizeof(int))){
        printf("nothing");
    }
    printf("\n");
}


/*////// Main Mode Function \\\\\\*/

void connection_mode(Image_Struct *image, Template_Library *templates){
    //Set Up Flood Fill
    Template_Location_List temp_list;
    Flood_Fill_Queue flood_fill;
    list_mode(image, templates, &temp_list);
    
    // Component boxes act as walls for the flood fill
    for(int i = 0; i < temp_list.num_found; i++){
        block_component(image, &temp_list.items[i]);
    }

    flood_fill->visited = allocate_grid(image->height, image->width);
    
    // For each component, flood fill from it and see which others it reaches
    for(int a = 0; a < temp_list.num_found; a++){
        int connected[temp_list.num_found];
        fill_from_component(image, &flood_fill, &temp_list.items[a]);
        for(int b = 0; b < temp_list.num_found; b++){
            connected[b] = (b != a) && touches_visited(image, &flood_fill, &temp_list.items[b]);
        }
        
        print_connections(a, connected, temp_list.num_found);
    }



    //Free the flood fill memory
    free_flood_fill(&flood_fill, image);
}