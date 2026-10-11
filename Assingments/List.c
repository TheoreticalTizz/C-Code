#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

struct Node list;

TimeList init_time_list(void) {
    TimeList list;
    list.times = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}

//list functions
/*//// Functions to process a ADS-B packet line \\\\*/
void ADSBPacket_function(char* line) {
    ADSBPacket packet;
    V2parse_adsb_line(line, &packet);
    // Check if the plane is already in the list
    struct Node* existing = scan_list(list.next, &packet.id);
    if (existing == NULL) {
        New_struct(&packet);
    } else {
        existing->packet = packet;
    }
}

void V2parse_adsb_line(const char* line, ADSBPacket* packet) {
    // Must copy the line because strtok modifies it
    char buffer[MAX_CHAR_LENGTH];
    strncpy(buffer, line, sizeof(buffer));
    buffer[MAX_CHAR_LENGTH - 1] = '\0';

    // Parse plane ID
    packet->id = atoi(buffer + 7);

    // Tokenize after the ID
    char* token = strtok(buffer + 7, ",");
    while (token != NULL) {

        if (strncmp(token, "time:", 5) == 0) {
            int hh, mm;
            sscanf(token + 5, "%d:%d", &hh, &mm);
            packet->time = hh * HOUR_TO_SEC + mm * MIN_TO_SEC;   // convert to seconds since midnight
        }
        else if (strncmp(token, "N:", 2) == 0) {
            packet->north = (atof(token + 2)) * KM_TO_M; //convert to meters?
        }
        else if (strncmp(token, "E:", 2) == 0) {
            packet->east = (atof(token + 2)) * KM_TO_M; //convert to meters?
        }
        else if (strncmp(token, "alt:", 4) == 0) {
            packet->altitude = atoi(token + 4);
        }
        else if (strncmp(token, "head:", 5) == 0) {
            packet->heading = atof(token + 5);
        }
        else if (strncmp(token, "speed:", 6) == 0) {
            packet->speed = atof(token + 6);
        }

        token = strtok(NULL, ",");
    }
}


struct Node* scan_list(struct Node* head, int* id) {   
    struct Node* current = head;
    while (current != NULL) {
        if (current->packet.id == *id) {
            return current;   // 2. return the pointer itself, not 1
        }
        current = current->next;
    }
    return NULL;   // 3. NULL instead of 0, meaning "not found"
}

//Create New Plane Structure //Insert at end of list Function
void New_struct(ADSBPacket* packet) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    new_node->packet = *packet;
    new_node->next = NULL;

    // Insert at the end of the list
    if (list.next == NULL) {
        list.next = new_node; // First node
    } else {
        struct Node* current = list.next;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

//Free singular plane
void remove_plane(struct Node* target_node) {
    struct Node* prev = &list;      // start "previous" at the sentinel itself
    struct Node* current = list.next;

    while (current != NULL) {
        if (current == target_node) {
            prev->next = current->next;   // relink — works identically whether
                                        // prev is the sentinel or a real node
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}
///Free All
void Free_all(struct Node* head) {
    struct Node* current = head;
    struct Node* next_node;

    while (current != NULL) {
        next_node = current->next;
        free(current);
        current = next_node;
    }
}

/*  ///List Functions \\\ */
void append_time(TimeList* list, double value) {
    if (list->count == list->capacity) {
        list->capacity = (list->capacity == 0) ? 4 : list->capacity * 2;  // grow by doubling, not by 1
        list->times = (double*)realloc(list->times, list->capacity * sizeof(double));
    }
    list->times[list->count] = value;
    list->count++;
}

void free_time_list(TimeList* list) {
    free(list->times);   // safe even if times is NULL
    list->times = NULL;
    list->count = 0;
    list->capacity = 0;
}