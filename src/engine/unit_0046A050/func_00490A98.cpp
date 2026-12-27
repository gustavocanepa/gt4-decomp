/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Measures a formatted text: runs the formatter func_00493C70 with the measuring callback func_00492ED0 from x = 0 and
 * returns the x it ends at. The colour is restored and the previous glyph forgotten. Returns 0 when wrapping is on. */
#include "text_state.h"

extern "C" int func_00493C70(TextState *state, DrawChar draw, char *out, const char *format, __builtin_va_list args);
extern "C" s32 func_00492ED0(s32 code, char *out, TextState *state);

extern "C" f32 func_00490A98(TextState *self, const char *format, ...) {
    if (self->wrap != 0) return 0.0f;
    __builtin_va_list args;
    __builtin_stdarg_start(args, format);
    s32 color = self->color;
    self->x = 0.0f;
    func_00493C70(self, func_00492ED0, 0, format, args);
    self->color = color;
    self->previous = 0;
    return self->x;
}
