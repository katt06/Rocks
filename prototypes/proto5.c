
//valid bits

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

//Check if input has an even number of 1 bits (even parity)
bool valid_bits(unsigned int hex)
{
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s with bits = %x\n", __func__, hex);

    int count = 0;
    while(hex)
    {
        //add 1 if lowest bit is 1
        count += hex & 1;
        hex >>= 1; //shifting right by 1
    }

    bool even = (count %2 == 0);
	 
	if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s with valid = %d and bit count of %d\n", __func__, even, count);
    
    return even;
}

int main() {
    unsigned int hex = 00030210;

    if (valid_bits(hex)) {
        printf("Bits are valid\n");
    } else {
        printf("Bits are invalid\n");
    }

    return 0;
}