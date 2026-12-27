/* Lays out and draws `count` lines of a text, each measured first and then aligned left, centred or right inside
 * [left, right]; every line moves y by `step`. */
#include "text_state.h"

extern "C" int func_00490C48(const char *text);
extern "C" void *func_005A6AB0(void *dst, const void *src, unsigned size);
extern "C" s32 func_00492ED0(s32 code, char *out, TextState *state);
extern "C" s32 func_00492EA8(s32 code, char *out, TextState *state);
extern "C" int func_00493C70(TextState *state, DrawChar draw, char *out, const char *format, __builtin_va_list args);
extern "C" int func_004940E8(TextState *state, DrawChar draw, int nested, const char *text);
extern "C" int func_00491AC0(Font *font);

extern "C" void func_00491028(TextState *self, const char *text, __builtin_va_list args, int count, int formatted,
                              int measureOnly, f32 step) {
    if (count <= 0) return;
    int remaining = count;
    do {
        int n = func_00490C48(text);
        char *line = (char *)__builtin_alloca(n + 1);
        func_005A6AB0(line, text, n + 1);
        text += n + 1;
        line[n] = 0;
        self->x = 0.0f;
        FontGlyph *previous = self->previous;
        if (formatted) func_00493C70(self, func_00492ED0, 0, line, args);
        else func_004940E8(self, func_00492ED0, 1, line);
        f32 width = self->x - (func_00491AC0(self->font) / 2) * self->scale_x;
        if (self->text_width < width) self->text_width = width;
        self->previous = previous;
        u32 align = self->align_flags & 3;
        f32 span = self->right - self->left;
        if (align == 1) self->x = (span - width) * 0.5f;
        else if (align == 2) self->x = span - width;
        if (!measureOnly) {
            if (formatted) func_00493C70(self, func_00492EA8, 0, line, args);
            else func_004940E8(self, func_00492EA8, 0, line);
        }
        self->y += step;
    } while (--remaining);
}
