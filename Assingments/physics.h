#ifndef PHYSICS_H
#define PHYSICS_H

#include "message.h"   // needed because these prototypes use ADSBPacket

void current_velocity(ADSBPacket* packet, double* V_n, double* V_e);
void position_time(ADSBPacket* packet, double* V_n, double* V_e, double time, double* P_nt, double* P_et);
int area_check_pos(double* north, double* east, ADSBPacket* packet, int print_out);
int intercept_calc(double* D_V_n, double* D_V_e, double* D_P_n, double* D_P_e, double* T_int1, double* T_int2, double* T_next, double* min_h_dist);
void intersection_pos(double* D_V_n, double* D_V_e, double* T_int, double* P_n_T_check, double* P_e_T_check, double* P_n, double* P_e);
void sep_calc(ADSBPacket* packet1, ADSBPacket* packet2, double* t_check, double* min_sep, double* time);

#endif