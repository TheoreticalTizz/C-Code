#include <stdio.h>
#include <string.h>
#include <stdlib.h>




//datastructure 
typedef struct {
    int id;
    double time;
    double north;
    double east;
    int altitude;
    double heading;
    double speed;
} ADSBPacket;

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
    char buffer[256];
    strncpy(buffer, line, sizeof(buffer));
    buffer[255] = '\0';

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

float current_velocity(float *speed, float *heading){
    float V_n = *speed * cos(*heading);
    float V_e = *speed * sin(*heading);
    return V_n, V_e;
}

//Current 
void current_position(float *north, float *east, float *altitude, float *V_n, float *V_e, float time){
    *north += (*V_n) * time;
    *east += (*V_e) * time;
    // Altitude remains constant in this simple model
}