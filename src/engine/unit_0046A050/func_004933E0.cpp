#include "text_state.h"

extern "C" void func_00491FC0(Font *font, f32 x0, f32 y0, f32 x1, f32 y1, s32 u0, s32 v0, s32 u1, s32 v1);
extern "C" void func_00492198(WideImage *image, s32 code, f32 x0, f32 y0, f32 x1, f32 y1);
extern "C" s32 func_00492EF0(s32 code, DrawGlyph draw, DrawWide drawWide, TextState *state);

/* DrawChar callback: draws one character of a word-wrapped line. */
extern "C" s32 func_004933E0(s32 code, char *, TextState *state) {
    return func_00492EF0(code, func_00491FC0, func_00492198, state);
}
