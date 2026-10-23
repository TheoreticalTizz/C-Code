#include <stdio.h>
#include "functions.h"


int main(void){
    int people = 0;
    printf("Enter the number of names you wish to order: ");
    if (scanf("%d", &people) != 1 || people < 1) {
        return 1;
    }
    char names[people][MAX_NAME_LEN];
    printf("Enter the names: \n");
    read_names(names, people);
    sort_names(names, people);
    print_names(names, people);
    return 0;
}
