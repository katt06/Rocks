/*The physics.c file should contain simple formulas that do not depend on structs. The two recommended
functions are the above-mentioned elastic collision function and a function that returns the distance
between two points.*/

//Kate
#include <stdio.h>

#include "structs.h"
#include "proto3_physics.h"


//formula for resting velocity for a rock after it hits another rock
//feed it x velocity then y velocity
double elastic_va_final(double v_a, double mass_a, double v_b, double mass_b)
{
    double total_mass = mass_a + mass_b;
    double new_v_a = (v_a *(mass_a - mass_b) + (2*mass_b)* v_b) /total_mass;
    
    return new_v_a;
}

/*• Get the new velocity for the first rock by using the first rock data as object ‘a’ and the second
rock data as object ‘b’. Store that new value, but don’t update the first rock.
• Get the new velocity for the second rock by using the first rock data as object ‘b’ and the second
rock data as object ‘a’. Store that new value, but don’t update the second rock.
• Now update both rocks with the new values*/

int main(){
    struct Rock rock1 = {{2.0, 3.0, 5.0, 7.0}, 1, 10.0};
    struct Rock rock2 = {{4.0, 5.0, 6.0, 8.0}, 2, 15.0};

    //save new veocities before updating
    double new_vx1 = elastic_va_final(rock1.pv.x_velocity, rock1.mass,
                                     rock2.pv.x_velocity, rock2.mass);
    double new_vx2 = elastic_va_final(rock2.pv.x_velocity, rock2.mass,
                                      rock1.pv.x_velocity, rock1.mass);

    double new_vy1 = elastic_va_final(rock1.pv.y_velocity, rock1.mass,
                                      rock2.pv.y_velocity, rock2.mass);
    double new_vy2 = elastic_va_final(rock2.pv.y_velocity, rock2.mass,
                                      rock1.pv.y_velocity, rock1.mass);

    // Now update both rocks
    rock1.pv.x_velocity = new_vx1;
    rock2.pv.x_velocity = new_vx2;

    rock1.pv.y_velocity = new_vy1;
    rock2.pv.y_velocity = new_vy2;

    printf("Rock1 final velocity: (%.2f, %.2f)\n", rock1.pv.x_velocity, rock1.pv.y_velocity);
    printf("Rock2 final velocity: (%.2f, %.2f)\n", rock2.pv.x_velocity, rock2.pv.y_velocity);
    
    return 0;
}