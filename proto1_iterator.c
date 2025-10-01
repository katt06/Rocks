/*Write and use an iterator to iterate through the rocks. Functions such as move all rocks, draw all rocks,
and print all rocks would all call this iterator function and pass function pointers to it. All operations that
need a simple iteration of the rocks array would use this code. So draw all rocks would call the iterator
and pass in the address of the draw a rock function. Simple means no rock-rock interactions that would
mandate iterating the list whilst already iterating the list. The callbacks would take a single rock as their
only parameter.
It is up to you if you decide to typedef your rock functions. They all take a rock pointer as their only
parameter and do not have a return type.*/
//Kate
#include <stdio.h>
#include <stdlib.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

//#include "rock.h"
#include "structs.h"
#include "graphics.h"
#include "proto1_iterator.h"


void iterate(struct Sim *sim, void (*func) (struct Rock *rock)){
    for (int i = 0; i < sim->num_rocks; i++) {
        func(&sim->belt[i]);
    }
}

// Print a rock’s full info
void print_rock(struct Rock *rock) {
    printf("%7.0d Rock at (%7.4f, %7.4f), Velocity: (%6.2f, %6.2f), Mass: %.1f\n",
        rock->color, rock->pv.x_position, rock->pv.y_position,
        rock->pv.x_velocity, rock->pv.y_velocity, rock->mass);
}

int main()
{
    struct Sim sim = {0};

    //allocate belt
    sim.capacity = 4;
    sim.num_rocks = 0;
    sim.belt = malloc(sim.capacity * sizeof(struct Rock));

    //add a few rocks
    struct Rock r1 = { .pv = {1.0, 2.0, 0.0, 0.0}, .color = 1, .mass = 5.0, .sim = &sim };
    struct Rock r2 = { .pv = {2.0, 3.0, 0.5, -0.5}, .color = 2, .mass = 3.0, .sim = &sim };
    sim.belt[sim.num_rocks++] = r1;
    sim.belt[sim.num_rocks++] = r2;

    //itterate to print rocks
    printf("Printing all rocks:\n");
    iterate(&sim, print_rock);

    free(sim.belt);
    return 0;
}