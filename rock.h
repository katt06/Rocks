#include <stdbool.h>

//struct Rock; // forward declaration

// Type def for functions that operate on one rock
typedef void (*RockFunc)(struct Rock *rock);

/*
// Rock structure definition
typedef struct Rock {
    struct Sim *sim; // optional back-pointer
    // other rock fields...
} rock_t;
 */