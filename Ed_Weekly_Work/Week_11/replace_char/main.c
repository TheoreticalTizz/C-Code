/**
 * C program to replace all occurrence of a character with another in a string
 */
 
#include <stdio.h>
#include <string.h>

#define MAX_LEN 1024
 
 
/* Function declaration */
void replace(char * string, char toReplace, char replaceWith);
 
 
 
int main()
{
    char string[MAX_LEN];
    char line[MAX_LEN];
    char toReplace, replaceWith;

    printf("Enter any string: ");
    if (fgets(string, sizeof(string), stdin) == NULL) {
        return 1;
    }
    string[strcspn(string, "\n")] = '\0';   // remove the newline fgets keeps

    // Read each character as a whole line, so a space can be chosen too
    printf("Enter character to replace: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }
    toReplace = line[0];

    printf("Enter character to replace '%c' with: ", toReplace);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 1;
    }
    replaceWith = line[0];

    replace(string, toReplace, replaceWith);

    printf("String after replacing: %s\n", string);

    return 0;
}
 
 
 
 
/**
 * Replaces the all occurrence of a character
 * with another in given string.
 */
void replace(char * string, char toReplace, char replaceWith)
{
    while (*string != '\0') {
        if (*string == toReplace) {
            *string = replaceWith;
        }
        string++;
    }
}
