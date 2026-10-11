#include <math.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "physics.h"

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

/*
Δpnt_check​​=pn2t_check​​−pn1t_check​​      
Δpet_check​​=pe2t_check​​−pe1t_check      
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
            *T_next = NONE;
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

int area_check_pos(double* north, double* east, ADSBPacket* packet, int print_out) {
    double distance_squared = *north * *north + *east * *east;
    double radius_squared = AREA_RADIUS * AREA_RADIUS * (KM_TO_M * KM_TO_M);
    int Y_N = distance_squared <= radius_squared;
    if (!Y_N) {
        if (print_out) {
            printf("Aircraft (ID:%d) not currently in area of operation\n", packet->id);
        }
        struct Node* node = scan_list(list.next, &packet->id);
        if (node != NULL) {
            remove_plane(node);
        }
    }
    return Y_N;
}