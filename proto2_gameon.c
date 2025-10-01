//Kate
#include <stdbool.h>
#include "structs.h"

//the game is over if there are no rocks or if we hit the time limit.
bool game_is_on(struct Sim *sim)
{
    return (sim->elapsed_time < sim->time_limit) && (sim->num_rocks > 0);

}

int main(void) {
    struct Sim sim = {0};

    //test case 1: game should be on
    sim.elapsed_time = 5.0;
    sim.time_limit = 10.0;
    sim.num_rocks = 3;
    printf("Game is %s\n", game_is_on(&sim) ? "ON" : "OVER");

    //test case 2: no more rocks
    sim.num_rocks = 0;
    printf("Game is %s\n", game_is_on(&sim) ? "ON" : "OVER");

    //test case 3: time limit reached
    sim.elapsed_time = 15.0;
    sim.num_rocks = 2;
    printf("Game is %s\n", game_is_on(&sim) ? "ON" : "OVER");

    return 0;
}