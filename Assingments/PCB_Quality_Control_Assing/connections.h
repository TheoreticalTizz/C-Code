#ifndef CONNECTIONS_H
#define CONNECTIONS_H

// Finds which components are connected by traces, using a flood fill ('c' mode).

#include "components.h"

// One pixel position in the image
typedef struct {
    int row;
    int col;
} Pixel_Position;

// Everything the flood fill needs
typedef struct {
    unsigned char **visited;    // H x W grid: 1 if the pixel has been reached
    Pixel_Position *queue;      // pixels waiting to be explored (H x W slots)
    int front;                  // next pixel to take from the queue
    int rear;                   // next free slot in the queue
} Flood_Fill_Queue;

void block_component(Image_Struct *image, Template_Location *location);
void neighbour_check(Image_Struct *image, Flood_Fill_Queue *flood_fill, int row, int col);
int bound_check(Image_Struct *image, int row, int col);
void connection_mode(Image_Struct *image, Template_Library *templates);

#endif