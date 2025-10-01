/*Kate Tang*/

// system libraries rarely have bugs, do them first
#include <stdio.h>
#include <stdbool.h>

// custom libraries and things like custom libraries go here
#include "n2.h"
#include "debug.h"
#include "rx.h"
#include "constants.h"
#include "subscripts.h"

// my own header file is included dead last.  IT is MANDATORY!
#include "text.h"

//print time and print one rock
void master_print(FILE *fp, const double rock[], double elapsedT)
{

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    fprintf(fp, "Time:%7.4lf\n", elapsedT);

    print_rock(fp, rock);
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
    
}

//print details of one rock
void print_rock(FILE *fp, const double rock[])
{
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);    

    //read all rocks from input
    fprintf(fp, "%7d Rock at (%7.4f, %7.4f), Velocity: (%6.2f, %6.2f), Mass: %4.1f\n", 
        (int)rock[SS_COLOR], rock[SS_X], rock[SS_Y], rock[SS_VX], rock[SS_VY], rock[SS_MASS]);
	
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}






