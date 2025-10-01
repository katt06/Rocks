//draw a rock, put one rock onscreen

#include <stdio.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

#include "graphics.h"

//draws a single rock
void draw_a_rock(const double rock[])
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	rx_rock( (int)rock[SS_COLOR], rock[SS_X], rock[SS_Y], rock[SS_MASS]);  

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}

int main() {
    double rock[6] = {2, 10.0, 10.0, 0.0, 0.0, 7.0};

    //library must be intialized
    rx_initialize();
    rx_clear(); //clear screen
    draw_a_rock(rock); //draw one rock
    rx_refresh(); //push to screen
    microsleep(3000000);//wait 3 second
    rx_teardown(); //graphics must be torn down

    return 0;
}