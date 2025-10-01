//author: Kate Tang


// system libraries rarely have bugs, do them first
#include <stdio.h>
#include <stdbool.h>

// custom libraries and things like custom libraries go here
#include "n2.h"
#include "debug.h"
#include "rx.h"
#include "constants.h"
#include "subscripts.h"

#include "input.h"
#include "output.h"
#include "graphics.h"

#include "sim.h"

//take input, run sim loop, output (run the simulation)
int do_everything(){
	
	double rock[ROCK_SIZE];
	
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	int time_limit = master_input(stdin, rock);

	if(time_limit <= 0)
	{
		fprintf(stderr, "ERROR: invalid time limit\n");
		return 0;
	}

	sim_loop(time_limit, rock);

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);

	return time_limit;
}

//advance the sim while game is on
void sim_loop(double time_limit, double rock[])
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

	double elapsedT = 0.0;
	//double next_time_interval = 0.0;

	while(game_is_on(elapsedT, time_limit)){
		master_output(elapsedT, rock);
		move_stuff(rock);
		elapsedT += DELTA_T;
	}

	final_output(elapsedT, rock);

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);

}

//Game is on unless the elapsed time is at or past the time limit
bool game_is_on(double elapsedT, double time_limit)
{
	return elapsedT < time_limit;
}

//update positions/velocities
void move_stuff(double rock[])
{
	//update positions
	rock[SS_X] += rock[SS_VX] * DELTA_T;
	rock[SS_Y] += rock[SS_VY] * DELTA_T;

	wrap(rock);
}

// wrap rock position within sim space
void wrap(double rock[]) {
    // wrap X
    while (rock[SS_X] >= SPACEX) 
	{
		rock[SS_X] -= SPACEX;
	}
    while (rock[SS_X] < 0.0)
	{
		rock[SS_X] += SPACEX;
	}

    // wrap Y
    while (rock[SS_Y] >= SPACEY) 
	{
		rock[SS_Y] -= SPACEY;
	}
    while (rock[SS_Y] < 0.0)
	{
		rock[SS_Y] += SPACEY;
	}
}

