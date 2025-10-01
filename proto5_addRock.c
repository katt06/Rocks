#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"

#include "constants.h"
#include "subscripts.h"
#include "structs.h"

#include "input.h"

#include "proto5_addRock.h"

//add rock
bool add_rock(struct Sim *sim, const struct Rock *rock)
{
    // First-time allocation
    if (sim->belt == NULL) {
        sim->capacity = 4; // start small
        sim->num_rocks = 0;
        sim->belt = malloc(sim->capacity * sizeof(struct Rock));
        if (!sim->belt) return false; // malloc failed
    }

    // Resize if full
    if (sim->num_rocks >= sim->capacity) {
        sim->capacity *= 2;
        struct Rock *tmp = realloc(sim->belt, sim->capacity * sizeof(struct Rock));
        if (!tmp) return false; // realloc failed
        sim->belt = tmp;
    }

    // Copy rock into array
    sim->belt[sim->num_rocks] = *rock;
    sim->belt[sim->num_rocks].sim = sim;  // set back pointer
    sim->num_rocks++;

    return true;
}

int main(void) {
    struct Sim sim = {0}; // initialized to zero

    struct Rock r1 = {1.0, 2.0, 0.5, 0.5, 10.0, 1, NULL};
    struct Rock r2 = {3.0, 4.0, -0.2, 0.3, 15.0, 2, NULL};

    if (!add_rock(&sim, &r1)) {
        fprintf(stderr, "Failed to add r1\n");
        return 1;
    }
    if (!add_rock(&sim, &r2)) {
        fprintf(stderr, "Failed to add r2\n");
        return 1;
    }

    // Print results
    for (int i = 0; i < sim.num_rocks; i++) {
        printf("Rock %d at (%.2f, %.2f), mass=%.1f, color=%d\n",
                i,
               sim.belt[i].pv.x_position, sim.belt[i].pv.y_position,
               sim.belt[i].mass,
               sim.belt[i].color);
    }

    free(sim.belt); // cleanup
    return 0;
}