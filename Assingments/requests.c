#include <stdio.h>      // printf, used in all four functions
#include <stdlib.h>     // atoi, used in get_plane_id
#include <string.h>     // strtok, used in get_plane_id
#include "message.h"    // ADSBPacket, struct Node, TimeList, and the shared #defines (KM_TO_M, NONE, etc.)
#include "list.h"        // scan_list, the extern `list` global, init_time_list/append_time/free_time_list
#include "physics.h"    // current_velocity, position_time, area_check_pos, sep_calc, intersection_pos
#include "requests.h"   // its own header — self-check, same pattern as List.c

int get_plane_id(int* plane_id, ADSBPacket* packet) {
    *plane_id = atoi(strtok(NULL, ",")); // Get the next token and convert to int

    //fetch plane packet from list
    struct Node* node = scan_list(list.next, plane_id);
    if (node == NULL) {
        printf("Aircraft (ID:%d) not currently in area of operation\n", *plane_id);
        return 0;// Plane not found
    }
    *packet = node->packet; // Copy the packet data to the provided pointer
    return 1;
}

/*    /// Plane Main three functions \\\   */

//Estimate Current position function
void est_pos(ADSBPacket* packet, double current_time, double *est_north, double *est_east) {  //est-north and est east are using packets, double up??
    double V_n, V_e;
    current_velocity(packet, &V_n, &V_e);
    position_time(packet, &V_n, &V_e, current_time, est_north, est_east);
    
    if (area_check_pos(est_north, est_east, packet, TRUE)) {
        //convert to km from meters
        *est_north /= KM_TO_M;
        *est_east /= KM_TO_M;
        printf("Aircraft (ID:%d): Estimated Position: N:%.1f,E:%.1f\n", packet->id, *est_north, *est_east);
    }
}

//Number of planes within area of Plane function
void num_contacts(struct Node* head, double* current_time) {
    int count = 0;
    struct Node* current = head;
    ADSBPacket* packet;
    while (current != NULL) {
        struct Node* next_node = current->next;
        packet = &current->packet;
        double V_n, V_e;
        current_velocity(packet, &V_n, &V_e);
        double P_n, P_e;
        position_time(packet, &V_n, &V_e, *current_time, &P_n, &P_e);
        if (area_check_pos(&P_n, &P_e, packet, FALSE)) {
            count++;
        }
        current = next_node; 
    }
    printf("Currently tracking %d aircraft\n", count);
}

//Seperation check function
void sep_check(ADSBPacket* main_packet, double* t_check, double* min_sep) {
    //velocity and position of main plane
    double V_n, V_e;
    double P_n, P_e;
    current_velocity(main_packet, &V_n, &V_e);
    position_time(main_packet, &V_n, &V_e, *t_check, &P_n, &P_e);
    if(!area_check_pos(&P_n, &P_e, main_packet, TRUE)) {
        return; // Plane is not in the area of operation, no need to check separation
    }
    ADSBPacket* current_packet;
    TimeList time_list = init_time_list();
    double ISSUE_time, next_ISSUE_time = NONE;
    // Iterate through the linked list to check separation with other planes
    struct Node* current = list.next;
    while (current != NULL) {
        //expandable list to store all time values.
        current_packet = &current->packet;
        if (current_packet->id != main_packet->id && abs(main_packet->altitude - current_packet->altitude) < 750) { // Skip the same plane and if they are not within 750m altitude difference
            sep_calc(main_packet, current_packet, t_check, min_sep, &ISSUE_time);
            //insert into list
            append_time(&time_list, ISSUE_time);
        }
        current = current->next;
    }
    //calculate first seperation issue then print. print: loacation.
    for (int i = 0; i < time_list.count; i++) {
        if (time_list.times[i] != NONE) {
            if (next_ISSUE_time > time_list.times[i] || next_ISSUE_time == NONE) {//find the next positive issue time greater and equal to zero
                next_ISSUE_time = time_list.times[i];
            }
            // Process the time value
        }
    }
    if (next_ISSUE_time >= 0) {
        double est_north, est_east;
        double V_n, V_e;
        current_velocity(main_packet, &V_n, &V_e);
        intersection_pos(&V_n, &V_e, &next_ISSUE_time, &P_n, &P_e, &est_north, &est_east);
     
        //convert to km from meters
        est_north /= KM_TO_M;
        est_east /= KM_TO_M;
        printf("Separation issue: N:%.1f,E:%.1f\n", est_north, est_east);
    } else {
        printf("No separation issues\n");
    }
    free_time_list(&time_list);
}


/*--------------------------------------------*/