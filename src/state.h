#ifndef _STATE_H
#define _STATE_H

#include "stringer.h"

typedef struct
{
    float time_of_last_bksp;
    bool is_minimized;
    String *active_query;
    String *last_search;
} State;

#endif // _STATE_H
