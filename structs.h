#include <stdio.h>

struct Sim; //forward declaration

struct PandV
{
    double x_velocity;
    double y_velocity;
    double x_position;
    double y_position;
};

struct Rock
{
    struct PandV pv;
    int color;
    double mass;
    struct Sim *sim;
};

struct Ships
{
    struct PandV pv;
    int color;
    double mass;
    double angle;
    struct Sim *sim;
};

#define NUM_SHIPS 8

struct Sim
{
    double elapsed_time;
    double time_limit;
    FILE *in_fp;
    FILE *out_fp;

    struct Rock *belt; //dynamic array of rocks
    int num_rocks; //current number of rocks in the belt array
    int capacity; //allocated capacity of the belt array

    struct Ships ships[NUM_SHIPS];
};

struct Belt{
    struct Rock *array;
    int num_elements;
    int num_rocks;
};

