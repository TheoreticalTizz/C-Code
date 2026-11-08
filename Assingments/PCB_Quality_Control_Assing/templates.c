#include <stdio.h>
#include <stdlib.h>
#include "templates.h"
#include "memory.h"

static void allocate_templates(Template_Library *templates, int num_templates){
    templates->num_templates = num_templates;
    templates->bytes = malloc(templates->num_templates * 128 * sizeof(unsigned char));
    malloc_memory_check(templates->bytes);
}

// Free the template data made by read_templates.
void free_templates(Template_Library *templates){
    free(templates->bytes);
    templates->bytes = NULL;
    templates->num_templates = 0;
}

// Read the template library file into templates.
// Returns 0 on success, 1 if the file can't be opened or is too short.
int read_templates(Template_Library *templates, const char *filename){
    FILE *file = fopen(filename, "rb");
    if(file == NULL){
        return 1;
    }

    // byte 0 is the number of templates (read as 1 byte, not an int)
    unsigned char count;
    if(fread(&count, 1, 1, file) != 1){
        fclose(file);
        return 1;
    }

    // then TEMPLATE_BYTES per template; a short read means a broken file
    allocate_templates(templates, count);
    size_t expected = (size_t)count * TEMPLATE_BYTES;
    if(fread(templates->bytes, 1, expected, file) != expected){
        free_templates(templates);
        fclose(file);
        return 1;
    }

    fclose(file);
    return 0;
}

// Return the bit (0 or 1) at (row, col) of template number index.
int get_template_bit(Template_Library *templates, int index, int row, int col){
    unsigned char *template = templates->bytes + index * TEMPLATE_BYTES;
    return (template[row * BYTES_PER_ROW + col / BITS_PER_BYTE] >> (BITS_PER_BYTE - 1 - col % BITS_PER_BYTE)) & 1;
}

// Print the template as 32 lines of 32 characters, with '1' for a bright pixel and ' ' for a dark pixel.
static void print_template(Template_Library *templates, int index){
    printf("Template data:\n");
    for(int row = COMPONENT_SIZE - 1; row >= 0; row--){      // top row first
        for(int col = 0; col < COMPONENT_SIZE; col++){
            printf("%c", get_template_bit(templates, index, row, col) ? '1' : ' ');
        }
        printf("\n");
    }
}

// Convert text to a template index. Returns the index, or -1 if the text
// isn't a whole number or is outside 0 to num_templates - 1.
int parse_template_index(const char *text, int num_templates){
    char *end;
    long index = strtol(text, &end, 10);
    if(*end != '\0' || end == text){          // leftover characters, or no digits at all
        return -1;
    }
    if(index < 0 || index >= num_templates){  // checked as a long so huge numbers can't wrap
        return -1;
    }
    return (int)index;
}

/*////// Main Mode Functions \\\\\\*/

/*////// Main Mode Function \\\\\\*/

// 't' mode: print the template at template_index.
void template_mode(Template_Library *templates, int template_index){
    print_template(templates, template_index);
}