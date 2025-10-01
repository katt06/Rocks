//author: Kate Tang

#include <stdio.h>

#include "n2.h"
#include "rx.h"
#include "debug.h"
#include "constants.h"
#include "subscripts.h"

#include "graphics.h"
#include "text.h"

#include "output.h"

//Regular output from inside the sim loop (handles once per fram output)
void master_output(double elapsedT, const double rock[])
{

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    if(TEXT) master_print(stdout, rock, elapsedT);

    if(GRAPHICS) master_draw(elapsedT, rock);

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);

}

//Output for after the sim loop completes
void final_output(double elapsedT, const double rock[])
{

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: -> entering %s\n", __func__);

    if(TEXT) master_print(stdout, rock, elapsedT);

    if(GRAPHICS) final_draw(elapsedT, rock);

    if (DEBUG_ENEX) fprintf(stderr, "DEBUG: <- exiting %s\n", __func__);
}




