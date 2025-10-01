//author: Kate Tang


#define _GNU_SOURCE
//standard libraries
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <stdbool.h>

#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

#include "bits.h"
#include "graphics.h"
#include "structs.h"

//own header
#include "input.h"

//read input and treturn time. If any other functions discover erros, return immmedietly. */
int master_input(FILE *fp, double rock[])
{
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    unsigned int bits = read_bits(fp);

    //valid bits
    if(!valid_bits(bits))
    {
        fprintf(stderr, "ERROR: bits are not valid\n");
        return FAILURE;
    }

    //time to return (time limit)
    int return_time = time_from_bits(bits);

    //read all rocks
    if((read_all_rocks(fp, rock_from_bits(bits), rock)) == FAILURE) return FAILURE;
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with return_time = %d\n", __func__, return_time);
    return return_time;
}

//read count rocks into an array
int read_all_rocks(FILE *fp, int count, struct Rock *rock)
{
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    //looping through the (count) of rocks
    for(int i = 0; i < count; i++){
        //calling read_a_rock on each rock
        if(!read_a_rock(fp, rock)) {
            //if it fails, return -1;
            fprintf(stderr, "Error: failed to read rock\n");
            return FAILURE;
        }
    }

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
    
    return 0;
}

//read a single rock from the file into an array
bool read_a_rock(FILE *fp, const struct Rock *rock)
{
    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    /*
    int color;
    if(fscanf(fp, "%d", &color) != 1){
        fprintf(stderr, "ERROR: failed to read rock color\n");
        return 0;
    }
    rock[SS_COLOR] = (double)color;
    */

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

//read a single hex
unsigned int read_bits(FILE *fp)
{
    unsigned int bits;

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    if (fscanf(fp, "%x", &bits) == 1) {
        clear_comment(fp);
        fprintf(stderr, "DEBUG: Bits = 0x%08x\n", bits);
    }
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
    return bits;    
}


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