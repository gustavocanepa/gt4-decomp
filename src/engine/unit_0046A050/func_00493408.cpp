#include "text_state.h"

extern "C" s32 func_00492EF0(s32 code, DrawGlyph draw, DrawWide drawWide, TextState *state);

/* DrawChar callback: measures one character of a word-wrapped line. */
extern "C" s32 func_00493408(s32 code, char *, TextState *state) {
    return func_00492EF0(code, 0, 0, state);
}
