#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// GLOBAL DEFINES
#define MAX_CHAR_LENGTH 256 


//datastructure 
#include "message.h"

struct Node{
    ADSBPacket packet;
    struct Node* next;
}list;
//Parse ADS-B broadcast lines (#ADS-B:6,time:09:02,N:246.8,E:-246.8,alt:6500,head:-37.5,speed:270.0)

//F1
void V1parse_adsb_line(const char* line, ADSBPacket* packet) {
    // Check if the line starts with "#ADS-B:"
    if (strncmp(line, "#ADS-B:", 7) != 0) {
        fprintf(stderr, "Invalid ADS-B line format\n");
        return;
    }

    // Tokenize the line based on commas
    char* token = strtok((char*)line + 7, ",");
    while (token != NULL) {
        if (strncmp(token, "time:", 5) == 0) {
            sscanf(token + 5, "%lf", &packet->time);
        } else if (strncmp(token, "N:", 2) == 0) {
            sscanf(token + 2, "%lf", &packet->north);
        } else if (strncmp(token, "E:", 2) == 0) {
            sscanf(token + 2, "%lf", &packet->east);
        } else if (strncmp(token, "alt:", 4) == 0) {
            sscanf(token + 4, "%d", &packet->altitude);
        } else if (strncmp(token, "head:", 5) == 0) {
            sscanf(token + 5, "%lf", &packet->heading);
        } else if (strncmp(token, "speed:", 6) == 0) {
            sscanf(token + 6, "%lf", &packet->speed);
        }
        token = strtok(NULL, ",");
    }
}

//F2
void V2parse_adsb_line(const char* line, ADSBPacket* packet) {
    // Must copy the line because strtok modifies it
    char buffer[MAX_CHAR_LENGTH];
    strncpy(buffer, line, sizeof(buffer));
    buffer[MAX_CHAR_LENGTH - 1] = '\0';

    // Check prefix
    if (strncmp(buffer, "#ADS-B:", 7) != 0) {
        fprintf(stderr, "Invalid ADS-B line format\n");
        return;
    }

    // Parse plane ID
    packet->id = atoi(buffer + 7);

    // Tokenize after the ID
    char* token = strtok(buffer + 7, ",");
    while (token != NULL) {

        if (strncmp(token, "time:", 5) == 0) {
            int hh, mm;
            sscanf(token + 5, "%d:%d", &hh, &mm);
            packet->time = hh * 60 + mm;   // convert to minutes
        }
        else if (strncmp(token, "N:", 2) == 0) {
            packet->north = atof(token + 2);
        }
        else if (strncmp(token, "E:", 2) == 0) {
            packet->east = atof(token + 2);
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


//Read ADS-B Packet

void read_adsb_packet(FILE* file, ADSBPacket* packet) {
    char line[256];
    while (fgets(line, sizeof(line), file)) {
        // Check if the line starts with "#ADS-B:"
        if (strncmp(line, "#ADS-B:", 7) == 0) {
            //Parse Function Here:
            V2parse_adsb_line(line, packet); 
            break; // Exit after parsing the first valid ADS-B line
        }
    }
}


//Current velocity function

// float current_velocity(float *speed, float *heading){
//     float V_n = *speed * cos(*heading);
//     float V_e = *speed * sin(*heading);
//     return V_n, V_e;
// }

// //Current 
// void current_position(float *north, float *east, float *altitude, float *V_n, float *V_e, float time){
//     *north += (*V_n) * time;
//     *east += (*V_e) * time;
//     // Altitude remains constant in this simple model
// }

//Scan Linked List Function

int scan_list(struct Node* head, int id) {
    struct Node* current = head;
    while (current != NULL) {
        if (current->packet.id == id) {
            return 1; // Found
        }
        current = current->next;
    }
    return 0; // Not found
}
//Read Line
void load_packets(void) {
    // FILE* fp = fopen("exampl_input_001", "r");
    // if (fp == NULL) {
    //     perror("Could not open input file");
    //     return;
    // }

    // char line[MAX_CHAR_LENGTH];

    // while (fgets(line, sizeof(line), fp) != NULL) {
    //     if (strncmp(line, "#ADS-B:", 7) == 0) {
    //         ADSBPacket packet = {0};
    //         V2parse_adsb_line(line, &packet);
    //         New_struct(&packet);
    //     } else if (line[0] == '*') {
    //         // Parse request here
    //     }
    // }


    
    FILE* fp = fopen("exampl_input_001", "r");   // or just use stdin later
    char line[MAX_CHAR_LENGTH];

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "#ADS-B:", 7) == 0) {
            ADSBPacket packet;
            V2parse_adsb_line(line, &packet);
            // ...find-or-insert `packet` into your tracked list here...
        } else if (line[0] == '*') {
            // ...parse request time/ID, dispatch to close/est_pos/num_contacts/check_separation...
        }
    }
    fclose(fp);  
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

//Free Linked List function (when planes leave the airspace and end of program)
///Free singluar
Free_plane(struct Node* node) {
    if (node != NULL) {
        free(node);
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
//Print List and ADSB Packet Function
void print_list(struct Node* head) {
    struct Node* current = head;
    while (current != NULL) {
        ADSBPacket* packet = &current->packet;
        printf("ID: %d, Time: %.2f, North: %.2f, East: %.2f, Altitude: %d, Heading: %.2f, Speed: %.2f\n",
               packet->id, packet->time, packet->north, packet->east,
               packet->altitude, packet->heading, packet->speed);
        current = current->next;
    }
}
//Update ADSB Packet Function (when planes send new ADSB packets)
