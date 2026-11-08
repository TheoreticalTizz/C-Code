#ifndef TEMPLATES_H
#define TEMPLATES_H

// Reads the binary template library file and prints templates ('t' mode).

#define COMPONENT_SIZE 32   // templates and components are 32 x 32 pixels
#define BITS_PER_BYTE   8
#define BYTES_PER_ROW   (COMPONENT_SIZE / BITS_PER_BYTE)       // 4
#define TEMPLATE_BYTES  (COMPONENT_SIZE * BYTES_PER_ROW)       // 128

// All templates from the library file, stored as raw bytes
// (1 bit per pixel, 128 bytes per template, bottom row first).
typedef struct {
    int num_templates;      // number of templates (N, byte 0 of the file)
    unsigned char *bytes;   // N x 128 bytes of template data
} Template_Library;

int read_templates(Template_Library *templates, char *filename);
void allocate_templates(Template_Library *templates, int num_templates);
void free_templates(Template_Library *templates);
void print_template(Template_Library *templates, int index);
int template_mode(Template_Library *templates, int template_index);
int get_template_bit(Template_Library *templates, int index, int row, int col);

#endif