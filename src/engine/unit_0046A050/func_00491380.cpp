/* Draws (func_00492EA8) or only measures (func_00492ED0) one text, through the formatter func_00493C70 when `formatted`
 * is set and as it stands through func_004940E8 otherwise. */
#include "text_state.h"

extern "C" int func_00493C70(TextState *state, DrawChar draw, char *out, const char *format, __builtin_va_list args);
extern "C" int func_004940E8(TextState *state, DrawChar draw, int nested, const char *text);
extern "C" s32 func_00492EA8(s32 code, char *out, TextState *state);
extern "C" s32 func_00492ED0(s32 code, char *out, TextState *state);

extern "C" void func_00491380(TextState *self, const char *text, __builtin_va_list args, s32 formatted, s32 measureOnly) {
    if (measureOnly == 0) {
        if (formatted != 0) {
            func_00493C70(self, func_00492EA8, 0, text, args);
            return;
        }
        func_004940E8(self, func_00492EA8, 0, text);
        return;
    }
    if (formatted != 0) {
        func_00493C70(self, func_00492ED0, 0, text, args);
        return;
    }
    func_004940E8(self, func_00492ED0, 1, text);
}
