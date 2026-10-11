#ifndef REQUESTS_H
#define REQUESTS_H

#include "message.h"   // needed because these prototypes use ADSBPacket

int get_plane_id(int* plane_id, ADSBPacket* packet);
void est_pos(ADSBPacket* packet, double current_time, double* est_north, double* est_east);
void num_contacts(struct Node* head, double* current_time);
void sep_check(ADSBPacket* main_packet, double* t_check, double* min_sep);

#endif