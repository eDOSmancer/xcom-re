/* In place of the game.h of each program: the same three headers, then the variables the timer interrupt changes. */
#ifndef NATIVE_GAME_H
#define NATIVE_GAME_H
#include "types.h"
#include "globals.h"
#include "tags.h"       /* made by build.py: the structs that only prototypes name */
#include "protos.h"
#ifdef OWN_STATICS
#include OWN_STATICS     /* made by build.py: the source has its own static copy of a shared function */
#endif
#include "polled.h"     /* made by build.py: one #define for each volatile variable of globals.h */
#endif
