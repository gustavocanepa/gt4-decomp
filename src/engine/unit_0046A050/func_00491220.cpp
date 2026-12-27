/* Lays out and optionally draws one line of items with left, centre or right alignment (inferred from the flags &
 * 3 test and the formulas (box - width) * 0.5 and box - width). The cursor x is set to 0; if there is no cached
 * width (cached_width <= 0) the line is measured by walking the items with the callback func_00492ED0 (through
 * func_00493C70 when formatted is set, else func_004940E8; formatted is inferred from the extra count argument
 * only the first takes), otherwise the cached width is used and the cache is cleared. The width goes to
 * text_width, the box width is right - left, and the cursor x becomes the centre or right offset for alignment 1
 * or 2. Unless measureOnly is set, the items are walked again with func_00492EA8 (the drawing pass, inferred).
 * Last, cursor y advances by lineAdvance. The field at +0x78 is saved and restored around the measure pass
 * (purpose unknown). */
#include "text_state.h"

extern "C" s32 func_00492ED0(s32 code, char *out, TextState *state);
extern "C" s32 func_00492EA8(s32 code, char *out, TextState *state);
extern "C" int func_00493C70(TextState *state, DrawChar draw, char *out, const char *format, __builtin_va_list args);
extern "C" int func_004940E8(TextState *state, DrawChar draw, int nested, const char *text);

extern "C" void func_00491220(TextState *self, const char *text, __builtin_va_list args, int formatted, int measureOnly, f32 lineAdvance) {
    self->x = 0.0f;
    f32 cached = self->cached_width;
    f32 zero = self->x;
    FontGlyph *saved = self->previous;
    f32 lineWidth;
    if (cached <= zero) {
        if (formatted != 0) func_00493C70(self, func_00492ED0, 0, text, args);
        else func_004940E8(self, func_00492ED0, 1, text);
        lineWidth = self->x;
    } else {
        self->cached_width = zero;
        lineWidth = cached;
    }
    u32 align = self->align_flags & 3;
    self->previous = saved;
    f32 boxWidth = self->right - self->left;
    self->text_width = lineWidth;
    if (align == 1) {
        self->x = (boxWidth - lineWidth) * 0.5f;
    } else if (align == 2) {
        self->x = boxWidth - lineWidth;
    }
    if (measureOnly == 0) {
        if (formatted != 0) func_00493C70(self, func_00492EA8, 0, text, args);
        else func_004940E8(self, func_00492EA8, 0, text);
    }
    self->y = self->y + lineAdvance;
}
