
//Kate
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdbool.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"

#include "constants.h"
#include "subscripts.h"
#include "structs.h"

//#include "input.h"
#include "proto5_addRock.h"


//own header
#include "proto4_input.h"

// Reads and discards a single comment line from the input file
void clear_comment(FILE *fp)
{
    // use getline to clear the comment
    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    read = getline(&line, &len, fp);
    if (read == -1)
    {
        // handle error or end of file
        fprintf(stderr, "ERROR: clear_comment failed to read or end of file\n");
    }
    else
    {
        if (DEBUG) fprintf(stderr, "DEBUG: clear_comment read %s", line);
    }

    free(line);
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
    return;
}

//read a single rock from the file into an array
bool read_a_rock(FILE *fp, struct Rock *rock)
{
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);
    clear_comment(fp);
    //read 5 vals into the rock array
    int read = fscanf(fp,"%d %lf %lf %lf %lf %lf\n", &rock->color, &rock->pv.x_position, &rock->pv.y_position, &rock->pv.x_velocity, &rock->pv.y_velocity, &rock->mass);

    if (read != (ROCK_SIZE)) {
        fprintf(stderr, "ERROR: failed to read rock data\n");
        return false;
    }
    
    clear_comment(fp);

	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);

    return true;
}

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


//read one rock from input, set its sim ptr, and call add rock
bool read_and_add_rock(FILE *fp, struct Sim *sim){
    
    if(DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);
    
    struct Rock rock; //temp rock

    //read rock data
    if(!read_a_rock(fp, &rock)){
        fprintf(stderr, "ERROR: read_and_add_rock could not read rock data\n");
        if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s (read failed)\n", __func__);
        return false;
    }

    //set sim ptr inside the rock
    rock.sim = sim;

    //add rock to sim
    if(!add_rock(sim, &rock)){
        fprintf(stderr, "ERROR: read_and_add_rock failed to add rock (malloc?)\n");
        if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s (add failed)\n", __func__);
        return false;
    }

    if(DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s (success)\n", __func__);
    return true;
}

int main(void) {
    struct Sim sim = {0};   // initialize to zeros

    FILE *fp = fopen("xM.rx", "r");
    if (!fp) {
        fprintf(stderr, "ERROR: could not open file\n");
        return 1;
    }

    sim.in_fp = fp;
    sim.out_fp = stdout;

    // Read rocks from file until EOF
    while (read_and_add_rock(fp, &sim)) {
        // keep reading until it fails (EOF or error)
    }

    // Print loaded data
    printf("Total rocks = %d\n", sim.num_rocks);
    for (int i = 0; i < sim.num_rocks; i++) {
        struct Rock *r = &sim.belt[i];
        printf("Rock %d: pos=(%.2f, %.2f), vel=(%.2f, %.2f), mass=%.1f, color=%d\n",
               i, r->pv.x_position, r->pv.y_position,
               r->pv.x_velocity, r->pv.y_velocity,
               r->mass, r->color);
    }

    fclose(fp);
    free(sim.belt);
    return 0;
}




