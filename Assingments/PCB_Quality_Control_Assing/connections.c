#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "connections.h"
#include "memory.h"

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

void set_up_flood_fill(Flood_Fill_Queue *flood_fill, Image_Struct *image, Template_Library *templates, Template_Location_List *temp_list){
    list_mode(image, templates, temp_list);
    //Set up the flood fill: allocate visited and the queue once.
    
    flood_fill->visited = malloc(image->height * sizeof(unsigned char *));
    malloc_memory_check(flood_fill->visited);
    for(unsigned int i = 0; i < image->height; i++){
        flood_fill->visited[i] = malloc(image->width * sizeof(unsigned char));
        malloc_memory_check(flood_fill->visited[i]);
    }
    flood_fill->queue = malloc(image->height * image->width * sizeof(Pixel_Position));
    malloc_memory_check(flood_fill->queue);
    
    //Block the boxes: mark every pixel inside every box as PIXEL_BLOCKED in image_array.
    for(int i = 0; i < temp_list->num_found; i++){
        block_component(image, &temp_list->items[i]);
    }
}

void flood_fill(Image_Struct *image, Template_Location_List temp_list, Flood_Fill_Queue flood_fill, int a){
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
}
/*////// Main Mode Functions \\\\\\*/


void connection_mode(Image_Struct *image, Template_Library *templates){
    //Set Up Flood Fill
    Template_Location_List temp_list;
    Flood_Fill_Queue flood_fill;

    set_up_flood_fill(&flood_fill, image, templates, &temp_list);
    
    //For each component A:
    for(int a = 0; a < temp_list.num_found; a++){
        //A) clear visited (all 0), and set front = back = 0
        flood_fill(image, temp_list, flood_fill, a);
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
        printf("Component %d connected to ", a);
        for(int c = 0; c < temp_list.num_found; c++){
            if(connected_components[c]){
                printf("%d ", c);
                found_connection = 1;
            }
        }
        if(!found_connection){
            printf("nothing");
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