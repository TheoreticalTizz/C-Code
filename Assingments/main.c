#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

//Personal Files
#include "message.h"
#include "physics.h"
#include "requests.h"
#include "list.h"

int read_line(char* line);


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
            printf("closing\n");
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
    ///Requests
    else if(strncmp(line, "*time:", 6) == 0) { 
        //Tokenize the line.
        char* token = strtok(line, ",");      //Time Token
        int hh, mm;
        sscanf(token + 6, "%d:%d", &hh, &mm); // saving the time from midnght in seconds
        double check_time = hh * HOUR_TO_SEC + mm * MIN_TO_SEC;

        token = strtok(NULL, ",");  //Tokenize the request line

        //close program
        if(strcmp(token, "close") == 0) {
            //close entire program
            return 1;
        }
        //Current Position check
        else if(strcmp(token, "est_pos") == 0) {
            //local scope varibles
            int plane_id;
            ADSBPacket plane_packet;
            //fetch plane id
            if (!get_plane_id(&plane_id, &plane_packet)) {
                return 0;
            }
            //Estimate current position
            est_pos(&plane_packet, check_time, &plane_packet.north, &plane_packet.east);
            return 0;
        }
        
        //number of planes within Area of operation
        else if(strcmp(token, "num_contacts") == 0) {
            
            num_contacts(list.next, &check_time);
            return 0;
        }
        //seperation check for plane
        else if(strcmp(token, "check_separation") == 0) {
            int plane_id;
            ADSBPacket plane_packet;
            double sep_dist = MIN_H_DIST; // Default minimum separation distance
            if (!get_plane_id(&plane_id, &plane_packet)) {
                return 0;
            }
            char* distance_token = strtok(NULL, ",");
            if (distance_token != NULL) {//if minimum distaance is provided use that
                char* end;
                double distance_km = strtod(distance_token, &end);
                if (end == distance_token || *end != '\0' || distance_km <= 0.0 || !isfinite(distance_km)) {
                    fprintf(stderr, "Minimum separation distance must be a positive number in kilometers\n");
                    return 0;
                }
                sep_dist = distance_km * KM_TO_M; //convert to meters
            }
            sep_check(&plane_packet, &check_time, &sep_dist);
            return 0;
        }
        else {
            fprintf(stderr, "Invalid line format\n"); 
            return 0;
        }
    }
    else {
        fprintf(stderr, "Invalid line format\n"); //just in case 
        return 0;
    }
}


