#ifndef LIST_H
#define LIST_H

#include "message.h"

extern struct Node list;   // the real one lives in list.c

void ADSBPacket_function(char* line);
void V2parse_adsb_line(const char* line, ADSBPacket* packet);
struct Node* scan_list(struct Node* head, int* id);
void New_struct(ADSBPacket* packet);
void remove_plane(struct Node* target_node);
void Free_all(struct Node* head);
TimeList init_time_list(void);
void append_time(TimeList* list, double value);
void free_time_list(TimeList* list);

#endif