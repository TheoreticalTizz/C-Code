#ifndef IMAGE_H
#define IMAGE_H

// Loads a BMP board image and converts it into a grid of 1s and 0s.
#define PIXEL_OFF        0
#define PIXEL_ON         1
#define PIXEL_BLOCKED    2     // inside a component box
#define COLOUR_THRESHOLD 381   // R + G + B above this is a bright (1) pixel

// Thresholded image: image_array[row][col] is PIXEL_ON or PIXEL_OFF,
// row 0 is the bottom of the image.
typedef struct {
    unsigned int height;
    unsigned int width;
    unsigned char **image_array;
} Image_Struct;

// Load a BMP image and convert it into a thresholded grid.
void load_image(char *location, Image_Struct *image_out);
// Allocate a grid with the given height and width.
unsigned char **allocate_grid(unsigned int height, unsigned int width);
// Free a grid made by allocate_grid.
void free_grid(unsigned char **grid, unsigned int height);
// Free the grid made by load_image.
void free_image(Image_Struct *image);

#endif