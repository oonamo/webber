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

#ifdef _WIN32
#if !defined(_AMD64_) && !defined(_68K_) && !defined(_MPPC_) &&                \
    !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_) &&                \
    !defined(_ARM_) && !defined(_ARM64_) &&                                    \
    (defined(_M_AMD64) || defined(_M_ARM64EC))
#define _AMD64_
#endif

#if !defined(_ARM_) && !defined(_68K_) && !defined(_MPPC_) &&                  \
    !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_) &&                \
    !defined(_ARM64_) && !defined(_ARM64EC_) && defined(_M_ARM)
#define _ARM_
#endif

#if !defined(_ARM64_) && !defined(_68K_) && !defined(_MPPC_) &&                \
    !defined(_X86_) && !defined(_IA64_) && !defined(_AMD64_) &&                \
    !defined(_ARM_) && !defined(_ARM64EC_) && defined(_M_ARM64)
#define _ARM64_
#endif

#if !defined(_68K_) && !defined(_MPPC_) && !defined(_X86_) &&                  \
    !defined(_IA64_) && !defined(_ARM_) && !defined(_ARM64_) &&                \
    !defined(_ARM64EC_) && defined(_M_ARM64EC)
#define _ARM64EC_
#endif

#if !defined(_68K_) && !defined(_MPPC_) && !defined(_X86_) &&                  \
    !defined(_IA64_) && !defined(_AMD64_) && !defined(_ARM_) &&                \
    !defined(_ARM64_) && !defined(_ARM64EC_) && defined(_M_M68K)
#define _68K_
#endif

#if !defined(_68K_) && !defined(_MPPC_) && !defined(_X86_) &&                  \
    !defined(_IA64_) && !defined(_AMD64_) && !defined(_ARM_) &&                \
    !defined(_ARM64_) && !defined(_ARM64EC_) && defined(_M_MPPC)
#define _MPPC_
#endif

#if !defined(_IA64_) && !defined(_68K_) && !defined(_MPPC_) &&                 \
    !defined(_X86_) && !defined(_M_IX86) && !defined(_AMD64_) &&               \
    !defined(_ARM_) && !defined(_ARM64_) && !defined(_ARM64EC_) &&             \
    defined(_M_IA64)
#define _IA64_
#endif

#define NOGDI
#define WIN32_LEAN_AND_MEAN

// HACK: Rename windows api stuff that conflict with raylib
#define CloseWindow CloseWindow_WinAPI
#define ShowCursor ShowCursor_WinAPI

#include <windef.h>
#include <winuser.h>

#undef CloseWindow
#undef ShowCursor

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

        return REQUEST_MINIMIZE;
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

void SetKeybindHook(void *cb)
{
#ifdef _WIN32
#endif
}
