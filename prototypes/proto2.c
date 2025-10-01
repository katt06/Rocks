/* You can test the motion control code that will live in sim as soon as you have text output. 
Don’t write all of sim, just the function that moves a rock. Then build a prototype to test that. 
It can use your print a rock function prototype code as a starting point. */

// system libraries rarely have bugs, do them first
#include <stdio.h>
#include <stdbool.h>

// custom libraries and things like custom libraries go here
#include "debug.h"

//mine
#include "proto1.h"
#include "constants.h"

//Rock data
#define COLOR     0
#define X_POS     1
#define Y_POS     2
#define X_VEL     3
#define Y_VEL     4
#define MASS      5

//takes current x and y positions and velocities
void move_rock(double rock[])
{
    //update positions
    rock[X_POS] += rock[X_VEL] * DELTA_T;
    rock[Y_POS] += rock[Y_VEL] * DELTA_T;

    
}

//from proto1
//passing rock data into an array of doubles and printing that rock
void print_rock(double rock[])
{
    //FILE *fptr = fopen("proto1.txt", "w");

    printf( "%7.0f Rock at (%.4f, %.4f), Velocity: (%.2f, %.2f), Mass: %4.1f\n", rock[COLOR], rock[X_POS], rock[Y_POS], rock[X_VEL], rock[Y_VEL], rock[MASS]);
    
    //another printf to let any failure be known
    //fclose(fptr);
}

int main()
{
    double rock[6] = {2, 10.0, 10.0, 3.0, 4.0, 7.0};
    double time = 3.0;

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    printf("Before:\n");
    print_rock(rock);
    for(double i = 0.0; i <= time; i+=DELTA_T){
        move_rock(rock);
    }
    printf("After:\n");
    print_rock(rock);

    //print the x and y of rock now.
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
    return 0; //END_SUCCESS
}
