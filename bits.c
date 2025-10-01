//author: Kate Tang

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

#define RX_SHIFT 8
#define RX_MASK 0x00001F00 //5 bits
#define TIME_SHIFT 16
#define TIME_MASK 0x03FF //10 bits

//Check if input has an even number of 1 bits (even parity)
bool valid_bits(unsigned int bits)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s with bits = %x\n", __func__, bits);

    int count = 0;
    while(bits)
    {
        //add 1 if lowest bit is 1
        count += bits & 1;
        
        bits >>= 1; //shifting right by 1
    }

    bool even = (count %2 == 0);
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with valid = %d and bit count of %d\n", __func__, even, count);
    
    return even;
}

//Get time field from bits
int time_from_bits(unsigned int bits)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s with bits = %x\n", __func__, bits);

    //shift 10 bits and mask
    int time = (bits >> TIME_SHIFT) & TIME_MASK;

	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with %d seconds\n", __func__, time);
    return time;
}

//get rock count from bits
int rock_from_bits(unsigned int bits)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s with bits = %x\n", __func__, bits);

    //mask and shift 5 bits
    int count = (bits & RX_MASK) >> RX_SHIFT;
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with rocks = %d\n", __func__, count);
    
    return count;
}