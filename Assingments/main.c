#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

// GLOBAL DEFINES
#define MAX_CHAR_LENGTH 256 
#define M_PI 3.14159265358979323846
#define MIN_H_DIST 100000.0 // 100 km in meters
#define NONE -999999999.0 // Used to indicate no intersection in separation check
#define KM_TO_M 1000.0 // Conversion factor from kilometers to meters
#define DEGREE 180.0 // Conversion factor for degrees to radians
#define MIN_TO_SEC 60.0 // Conversion factor from minutes to seconds
#define HOUR_TO_SEC 3600.0 // Conversion factor from hours to seconds
#define AREA_RADIUS 350.0 // Area of operation radius in kilometers

//datastructure 
#include "message.h"

struct Node{
    ADSBPacket packet;
    struct Node* next;
} list;

typedef struct {
    double* times;
    int count;
    int capacity;
} TimeList;

TimeList init_time_list(void) {
    TimeList list;
    list.times = NULL;
    list.count = 0;
    list.capacity = 0;
    return list;
}


//Predeclarations
int read_line(char* line);
void ADSBPacket_function(char* line);
void V2parse_adsb_line(const char* line, ADSBPacket* packet);
struct Node* scan_list(struct Node* head, int* id);
void New_struct(ADSBPacket* packet);
int get_plane_id(int* plane_id, ADSBPacket* packet);
void est_pos(ADSBPacket* packet, double current_time, double* est_north, double* est_east);
void sep_check(ADSBPacket* main_packet, double* t_check, double* min_sep);
void current_velocity(ADSBPacket* packet, double* V_n, double* V_e);
void position_time(ADSBPacket* packet, double* V_n, double* V_e, double time, double* P_nt, double* P_et);
void sep_calc(ADSBPacket* packet1, ADSBPacket* packet2, double* t_check, double* min_sep, double* time);
void append_time(TimeList* list, double value);
void free_time_list(TimeList* list);
int intercept_calc(double* D_V_n, double* D_V_e, double* D_P_n, double* D_P_e, double* T_int1, double* T_int2, double* T_next, double *min_h_dist);
void intersection_pos(double *D_V_n, double *D_V_e, double *T_int, double *P_n_T_check, double *P_e_T_check, double *P_n, double *P_e);
int area_check_pos(double* north, double* east, ADSBPacket* packet);
int area_check_packet(ADSBPacket* packet);
int Sep_Reqest_check(char* line, double* T_check, int* A_ID, double* min_sep);

//main
int main(void){
    //while loop function to keep program running until user exits
    char line[MAX_CHAR_LENGTH];
    while(1){
        //Read File for tests code
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;
        }

        //take line input into  reading funtion
        if (read_line(line) == 1){
            //close program
            printf("Closing\n");
            Free_all(list.next);
            exit(0);
        }

    }



}





int read_line(char* line) {
    line[strcspn(line, "\r\n")] = '\0';

    //ADS-B Packet
    if (strncmp(line, "#ADS-B:", 7) == 0) {
        ADSBPacket_function(line);
        return 0;
    }
    ///Requests  all start with *time:<hour>:<minute>,<request_ID>,<request data 1>,<request data 2>,
    else if(strncmp(line, "*time:", 6) == 0) { 
        //tokenize the line.
        char* token = strtok(line, ",");      // token 1: "*time:09:25"
        int hh, mm;
        sscanf(token + 6, "%d:%d", &hh, &mm); // saving the time from midnght in seconds
        int time = hh * HOUR_TO_SEC + mm * MIN_TO_SEC;

        token = strtok(NULL, ",");  //tokenize the request line

        //close program (Example: *time:09:45,close)
        if(strcmp(token, "close") == 0) {
            //close entire program
            return 1;
        }
        //Current Position check (Example: *time:<hour>:<minute>,est_pos,<Aircraft_ID>)
        else if(strcmp(token, "est_pos") == 0) {
            //local scope varibles
            int plane_id;
            ADSBPacket plane_packet;
            //fetch plane id
            if (!get_plane_id(&plane_id, &plane_packet)) {
                return 0;
            }
            //Estimate current position
            est_pos(&plane_packet, time, &plane_packet.north, &plane_packet.east);
            return 0;
        }
        
        //number of planes within check
        else if(strcmp(token, "num_contacts") == 0) {
            return 0;
        }
        //seperation check with unique plane
        else if(strcmp(token, "check_separation") == 0) {
            int plane_id;
            ADSBPacket plane_packet;
            double sep_dist = MIN_H_DIST; // Default minimum separation distance
            if (!get_plane_id(&plane_id, &plane_packet)) {
                return 0;
            }
            char* distance_token = strtok(NULL, ",");
            if (distance_token != NULL) {
                char* end;
                double distance_km = strtod(distance_token, &end);
                if (end == distance_token || *end != '\0' || distance_km <= 0.0 || !isfinite(distance_km)) {
                    fprintf(stderr, "Minimum separation distance must be a positive number in kilometers\n");
                    return 0;
                }
                sep_dist = distance_km * KM_TO_M;
            }
            double check_time = time;
            sep_check(&plane_packet, &check_time, &sep_dist);
            return 0;
        }
        else {
            fprintf(stderr, "Invalid line format\n"); //what the hell does fprintf do? look into!! 
            return 0;
        }
    }
    else {
        fprintf(stderr, "Invalid line format\n"); //what the hell does fprintf do? look into!! 
        return 0;
    }
}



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

//Parse ADS-B broadcast lines (#ADS-B:6,time:09:02,N:246.8,E:-246.8,alt:6500,head:-37.5,speed:270.0)
//Update ADSB Packet Function (when planes send new ADSB packets) Done
//V2 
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

/*------------------------------------------------------------------------------*/




//Free Linked List function (when planes leave the airspace and end of program)
///Free singluar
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

//check if plane is within area of operation (350km radius)
int area_check_packet(ADSBPacket* packet) {
    double distance_squared = packet->north * packet->north + packet->east * packet->east;
    double radius_squared = AREA_RADIUS * AREA_RADIUS * (KM_TO_M * KM_TO_M); // AREA_RADIUS km radius squared in meters
    return distance_squared <= radius_squared;
}
int area_check_pos(double* north, double* east, ADSBPacket* packet) {
    double distance_squared = *north * *north + *east * *east;
    double radius_squared = AREA_RADIUS * AREA_RADIUS * (KM_TO_M * KM_TO_M); // AREA_RADIUS km radius squared in meters
    int Y_N = distance_squared <= radius_squared;
    if(!Y_N){//if plane is outside of area of operation, remove from list
        printf("Aircraft (ID:%d) not currently in area of operation\n", packet->id);
        //remove plane from list? or return value to decide later?
        struct Node* node = scan_list(list.next, &packet->id);
        if (node != NULL) {
            remove_plane(node);
        }
    }
    return Y_N;
}

int area_check_pos_silent(double* north, double* east, ADSBPacket* packet) {
    double distance_squared = *north * *north + *east * *east;
    double radius_squared = AREA_RADIUS * AREA_RADIUS * (KM_TO_M * KM_TO_M); // AREA_RADIUS km radius squared in meters
    int Y_N = distance_squared <= radius_squared;
    if(!Y_N){//if plane is outside of area of operation, remove from list
        //remove plane from list? or return value to decide later?
        struct Node* node = scan_list(list.next, &packet->id);
        if (node != NULL) {
            remove_plane(node);
        }
    }
    return Y_N;
}

/*    /// Plane Main three functions \\\   */

//Estimate Current position function
void est_pos(ADSBPacket* packet, double current_time, double *est_north, double *est_east) {  //est-north and est east are using packets, double up??
    double V_n, V_e;
    current_velocity(packet, &V_n, &V_e);
    position_time(packet, &V_n, &V_e, current_time, est_north, est_east);
    //convert to km from meters
    *est_north /= KM_TO_M;
    *est_east /= KM_TO_M;
    if (area_check_pos(est_north, est_east, packet)) {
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
        //get velocity and position of plane
        double V_n, V_e;
        current_velocity(packet, &V_n, &V_e);
        double P_n, P_e;
        position_time(packet, &V_n, &V_e, *current_time, &P_n, &P_e);
        //check if plane is within area of operation and remove, no printing
        if (area_check_pos_silent(&P_n, &P_e, packet)) {
            //if in area of operation, increment count
            count++;
        }
        
    }
    printf("Number of planes within area of operation: %d\n", count);
}

//Seperation check function
void sep_check(ADSBPacket* main_packet, double* t_check, double* min_sep) {
    //velocity and position of main plane
    current_velocity(main_packet, &main_packet->heading, &main_packet->speed);
    position_time(main_packet, &main_packet->heading, &main_packet->speed, *t_check, &main_packet->north, &main_packet->east);
    if(!area_check_pos(&main_packet->north, &main_packet->east, main_packet)) {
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
            if (next_ISSUE_time < time_list.times[i] || next_ISSUE_time == NONE) {
                next_ISSUE_time = time_list.times[i];
            }
            // Process the time value
        }
    }
    if (next_ISSUE_time >= 0) {
        double est_north, est_east;
        double V_n, V_e;
        current_velocity(main_packet, &V_n, &V_e);
        intersection_pos(&V_n, &V_e, &next_ISSUE_time, &main_packet->north, &main_packet->east, &est_north, &est_east);
     
        //convert to km from meters
        est_north /= KM_TO_M;
        est_east /= KM_TO_M;
        printf("Aircraft (ID:%d): Potential separation issue at time %.2f seconds: Estimated Position: N:%.1f, E:%.1f\n", main_packet->id, next_ISSUE_time, est_north, est_east);
    } else {
        printf("Aircraft (ID:%d): No potential separation issues detected.\n", main_packet->id);
    }
    free_time_list(&time_list);
}


/*--------------------------------------------*/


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
/*--------------------------------------------*/

/*   /// Plane Sub_Sub_Functions \\\ */
//Current velocity function

//Current 
void current_velocity(ADSBPacket* packet, double *V_n, double *V_e) {
    *V_n = packet->speed * sin(packet->heading * M_PI / DEGREE);
    *V_e = packet->speed * cos(packet->heading * M_PI / DEGREE);
}
 void position_time(ADSBPacket* packet, double *V_n, double *V_e, double time, double *P_nt, double *P_et) {
    *P_nt = packet->north + (*V_n) * (time - packet->time);
    *P_et = packet->east + (*V_e) * (time - packet->time);
 }
 //Using these equations, your program should be able to determine an estimate of an aircraft's future position {Yes, done}
 
 /* /// Determining potential separation issues between two aircraft \\\ */
 
 // if the difference in altitude between each aircraft is greater than 750 m
 // Minimum safe distance = 100km hoizontal, 750m vertical
/*
Δpnt_check​​=pn2t_check​​−pn1t_check​​      Problem: How do i store these values for each plane?
Δpet_check​​=pe2t_check​​−pe1t_check      Answer:Edit list structure to contain a float array or contain each value seperatly.
Δvn=vn2−vn1
Δve=ve2−ve1
*/

void sep_calc(ADSBPacket* packet1, ADSBPacket* packet2, double* t_check, double* min_sep, double *time) {
    
    //current velocity of both planes
    double V_M_n, V_M_e; //main plane
    double V_S_n, V_S_e; //current plane being checked against
    current_velocity(packet1, &V_M_n, &V_M_e);
    current_velocity(packet2, &V_S_n, &V_S_e);

    //current position of both planes
    double P_M_n, P_M_e; //main plane
    double P_S_n, P_S_e; //current plane being checked against
    position_time(packet1, &V_M_n, &V_M_e, *t_check, &P_M_n, &P_M_e);
    position_time(packet2, &V_S_n, &V_S_e, *t_check, &P_S_n, &P_S_e);

    //Delta values
    double D_V_n = V_S_n - V_M_n;
    double D_V_e = V_S_e - V_M_e;
    double D_P_n = P_S_n - P_M_n;
    double D_P_e = P_S_e - P_M_e;
    // Calculate intersection points
    double T_int1, T_int2, t_next;
    int intersection_count = intercept_calc(&D_V_n, &D_V_e, &D_P_n, &D_P_e, &T_int1, &T_int2, &t_next, min_sep);
    if(intersection_count == 0){
        *time = NONE; //Set it to a really low level to indicate no intersection
    }
    else if(intersection_count > 0){
        *time = t_next;
    }
}

int intercept_calc(double *D_V_n, double *D_V_e, double *D_P_n, double *D_P_e, double *T_int1, double *T_int2, double *T_next, double *min_h_dist) {
    double a, b, c;
    //a*(Δtint)² + bΔtint + c = 0
    a = pow(*D_V_n, 2) + pow(*D_V_e, 2);
    b = 2 * (*D_V_n * *D_P_n + *D_V_e * *D_P_e);
    c = pow(*D_P_n, 2) + pow(*D_P_e, 2) - pow(*min_h_dist, 2);
    double discriminant = pow(b, 2) - 4 * a * c;
    if(discriminant > 0) {
        *T_int1 = (-b + sqrt(discriminant)) / (2 * a);
        *T_int2 = (-b - sqrt(discriminant)) / (2 * a);
        // Determine the next intersection time in the (positive) future
        if (*T_int1 > 0 && *T_int2 > 0) {
            *T_next = fmin(*T_int1, *T_int2);
        } else if (*T_int1 > 0) {
            *T_next = *T_int1;
        } else if (*T_int2 > 0) {
            *T_next = *T_int2;
        } else {
            //T_next will contain the last most recent intersection time.
            *T_next = fmax(*T_int1, *T_int2);
        }
        return 2; //two intersection points
    }
    else if(discriminant == 0) {
        *T_int1 = *T_int2 = -b / (2*a);
        *T_next = *T_int1; // Use the single intersection point
        return 1; //one intersection point
    } 
    else {
        *T_next = NONE; // No intersection, no separation issue
        return 0; //no separation issue
    }
}

void intersection_pos(double *D_V_n, double *D_V_e, double *T_int, double *P_n_T_check, double *P_e_T_check, double *P_n, double *P_e) {
    *P_n = *P_n_T_check + *D_V_n * *T_int;
    *P_e = *P_e_T_check + *D_V_e * *T_int;
}

//Seperation Request Check [*time:<hour>:<minute>,check_separation,<Aircraft_ID>,<minimum_sep_distance>]
int Sep_Reqest_check(char *line, double *T_check, int *A_ID, double *min_sep) {
    // Parse the line to extract time, aircraft ID, and minimum separation distance
    if(strstr(line, "check_separation")) {
        sscanf(line, "*time:%lf,check_separation,%d,%lf", T_check, A_ID, min_sep);
        return 1; // Successfully parsed
    }
    return 0; // Failed to parse not asking for seperation check
}






/*--------------------------------------------*/