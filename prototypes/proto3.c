//rocks from bits (hands me bits and give back rock count)

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

#define RX_SHIFT 8
#define RX_MASK 0x00001F00 //the 5 bits we want

//find number of rocks in the isolated 5 bits of the unsigned int
int rock_from_bits(unsigned int hex)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s with bits = %x\n", __func__, hex);

    int count = (hex & RX_MASK) >> RX_SHIFT;
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with rocks = %d\n", __func__, count);
    
    return count;
}

int main()
{
    unsigned int bits = 0x00030210;
    int rockCount = rock_from_bits(bits);
    printf("Rock count of %d\n", rockCount);
    
    return(0); //END_SUCCESS
}
