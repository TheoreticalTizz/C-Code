#include <stdio.h>
#include <stdlib.h>

/*
 * file_w: copies everything read from standard input into the file named
 * on the command line. Input is read until EOF (Ctrl+D on a terminal),
 * at which point the file is flushed and closed.
 */
int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *out = fopen(argv[1], "w");
    if (out == NULL) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    int c;
    while ((c = getchar()) != EOF) {
        if (fputc(c, out) == EOF) {
            perror(argv[1]);
            fclose(out);
            return EXIT_FAILURE;
        }
    }

    if (ferror(stdin)) {
        perror("stdin");
        fclose(out);
        return EXIT_FAILURE;
    }

    if (fclose(out) == EOF) {
        perror(argv[1]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
