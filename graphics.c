// Copyright (c) 2025 Neil Kirby not for distribution without written permission
//this code is by Kate Tang augmenting code by Neil Kirby

#include <stdio.h>

#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"
#include "structs.h"

#include "graphics.h"

//puts one rock onscreen
/*
void draw_a_rock(struct Rock rock[])
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	rx_rock( (int)rock[SS_COLOR], rock[SS_X], rock[SS_Y], rock[SS_MASS]);  


	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}
*/
void draw_a_rock(const struct Rock *rock)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	rx_rock( (int)rock->color, rock->pv.x_position, rock->pv.y_position, rock->mass);  


	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}

//draw once per fram graphics
void master_draw(double et, const double rock[])
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);
	// Clear the screen
	rx_clear(); 
	rx_sim_time(et * 1000);

	draw_a_rock(rock);

	rx_refresh();
	microsleep(1000000 * DELTA_T);

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}   

//draw rocks for four seconds
void final_draw(double et, const double rock[])
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	double wait_time = 0.0; // seconds waited so far 

	while(wait_time < FOUR) {
	    master_draw(et, rock);
	    wait_time += DELTA_T; // increment the wait time
	}   

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}

