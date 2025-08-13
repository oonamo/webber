#ifndef _KEYBOARD_H
#define _KEYBOARD_H
#include "state.h"
#include "stdint.h"

uint8_t HandleKeys(State *state);

void SetKeybindHook();
#endif
