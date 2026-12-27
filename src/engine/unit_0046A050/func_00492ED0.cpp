#include "text_state.h"

extern "C" s32 func_00492978(s32 code, DrawGlyph draw, DrawWide drawWide, TextState *state);

/* DrawChar callback: measures one character, without drawing. */
extern "C" s32 func_00492ED0(s32 code, char *, TextState *state) {
    return func_00492978(code, 0, 0, state);
}
