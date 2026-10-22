#ifndef MESSAGE_H
#define MESSAGE_H

// GLOBAL DEFINES — moved here since multiple files need these
#define MAX_CHAR_LENGTH 256
#define M_PI 3.14159265358979323846
#define MIN_H_DIST 100000.0
#define NONE -999999999.0
#define KM_TO_M 1000.0
#define DEGREE 180.0
#define MIN_TO_SEC 60.0
#define HOUR_TO_SEC 3600.0
#define AREA_RADIUS 350.0

typedef struct {
    int id;
    double time;
    double north;
    double east;
    int altitude;
    double heading;
    double speed;
} ADSBPacket;

struct Node {
    ADSBPacket packet;
    struct Node* next;
};

typedef struct {
    double* times;
    int count;
    int capacity;
} TimeList;

#endif