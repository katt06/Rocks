//making the rock prototype 1
//text.c

#include <stdio.h> 
#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

//rock data 
#define COLOR     0
#define X_POS     1
#define Y_POS     2
#define X_VEL     3
#define Y_VEL     4
#define MASS      5

//copy format in file xCrunch.txt, in text.c, I'll complete the code

//passing rock data into an array of doubles and printing that rock
void print_rock(double rock[])
{
    FILE *fptr = fopen("proto1.txt", "w");

    fprintf(fptr, "%7.0f Rock at (%7.4f, %7.4f), Velocity: (%6.2f, %6.2f), Mass: %.1f\n", rock[COLOR], rock[X_POS], rock[Y_POS], rock[X_VEL], rock[Y_VEL], rock[MASS]);
    fclose(fptr);
}

int main()
{
    double rock[6] = {2, 2, 3, 3, 3, 4};
    print_rock(rock);
    
    return(0); //END_SUCCESS
}

