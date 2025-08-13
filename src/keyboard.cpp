#include "actions.h"
#include "raylib.h"
#include "state.h"
#include <stdint.h>

#ifndef BKSP_POLL_SINGLE
#define BKSP_POLL_SINGLE 0.2
#endif

#ifndef BKSP_POLL_REPEAT
#define BKSP_POLL_REPEAT 0.05
#endif

#define DEFAULT_SEARCH_QUERY "https://www.google.com/search?&q="

static inline uint8_t HandleNominalKeys(State *state)
{
    int cur_key;
    while ((cur_key = GetCharPressed()) != 0)
    {
        state->active_query.push_back(static_cast<char>(cur_key));
    }

    return 0;
}

static inline void ResetBkspTime(State *state) { state->time_of_last_bksp = 0; }

static inline uint8_t HandleBksp(State *state)
{
    float time_of_last_bksp = state->time_of_last_bksp;
    if (IsKeyPressedRepeat(KEY_BACKSPACE) &&
        time_of_last_bksp > BKSP_POLL_REPEAT)
    {
        ResetBkspTime(state);
        if (state->active_query.length() != 0)
        {
            state->active_query.pop_back();
        }
        return 0;
    }

    if (IsKeyDown(KEY_BACKSPACE) && time_of_last_bksp > BKSP_POLL_SINGLE)
    {
        ResetBkspTime(state);
        if (state->active_query.length() != 0)
        {
            state->active_query.pop_back();
        }
        return 0;
    }

    return 0;
}

static inline uint8_t HandleEnter(State *state)
{
    if (IsKeyPressed(KEY_ENTER) && !state->active_query.empty())
    {
        std::string query = DEFAULT_SEARCH_QUERY;
        query.append(state->active_query);
        TraceLog(LOG_INFO, "Query: '%s'", query.c_str());
        OpenURL(query.c_str());
        state->last_search = query;
        return REQUEST_EXIT;
    }

    return 0;
}

uint8_t HandleKeys(State *state)
{
    uint8_t request = 0;
    request |= HandleNominalKeys(state);
    request |= HandleBksp(state);
    request |= HandleEnter(state);

    return request;
}
