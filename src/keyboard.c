#include "actions.h"
#include "raylib.h"
#include "state.h"
#include "stringer.h"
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
        StringAppendChar(state->active_query, cur_key);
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
        StringPop(state->active_query);
        return 0;
    }

    if (IsKeyDown(KEY_BACKSPACE) && time_of_last_bksp > BKSP_POLL_SINGLE)
    {
        ResetBkspTime(state);
        StringPop(state->active_query);
        return 0;
    }

    return 0;
}

static inline uint8_t HandleEnter(State *state)
{
    if (IsKeyPressed(KEY_ENTER) && !StringIsEmpty(state->active_query))
    {
        String *query = StringFromRaw(DEFAULT_SEARCH_QUERY);
        StringAppend(query, state->active_query);
        OpenURL(query->rawstr);

        StringDestroy(state->last_search);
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
