#ifndef _STATE_H
#define _STATE_H

#include <string>

typedef struct
{
    float time_of_last_bksp;
    bool is_minimized;
    std::string active_query;
    std::string last_search;
} State;

#endif // _STATE_H
