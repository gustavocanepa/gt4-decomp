/* Measures a text: runs func_004940E8 with the measuring callback func_00492ED0 from x = 0 and returns the x it ends at.
 * The colour is restored and the previous glyph forgotten. Returns 0 when wrapping is on. */
#include "text_state.h"

extern "C" int func_004940E8(TextState *state, DrawChar draw, int nested, const char *text);
extern "C" s32 func_00492ED0(s32 code, char *out, TextState *state);

extern "C" f32 func_00490B38(TextState *self, const char *text) {
    if (self->wrap != 0) return 0.0f;
    s32 color = self->color;
    self->x = 0.0f;
    func_004940E8(self, func_00492ED0, 1, text);
    self->color = color;
    self->previous = 0;
    return self->x;
}
