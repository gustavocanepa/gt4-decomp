#include "text_state.h"

extern s32 D_00624988;
extern "C" void func_00491F98(void);
extern "C" void func_004923F8(WideImage *, f32, f32, f32, f32);
extern "C" s32 func_00490660(TextState *, f32);


extern "C" s32 func_00492748(s32 code, DrawWide draw, TextState *t) {
    Font *g = t->font;
    s32 kern = t->previous != 0;
    f32 sx = t->scale_x;
    f32 sy = t->scale_y;
    WideImage *image = t->image;
    f32 x0 = t->x + (f32)(g->wide_offset_x + kern) * sx;
    f32 y0 = t->y + (f32)g->wide_offset_y * sy;
    f32 x1 = x0 + (f32)g->wide_width * sx;
    f32 y1 = y0 + (f32)g->wide_height * sy;

    if (draw != 0 && image != 0) {
        f32 d = t->shadow;
        if (d > 0.0f) {
            s32 saved = D_00624988;
            D_00624988 = t->shadow_color;
            func_00491F98();
            draw(image, code, x0 + d, y0 + d, x1 + d, y1 + d);
            D_00624988 = saved;
            func_00491F98();
            func_004923F8(image, x0, y0, x1, y1);
        } else {
            draw(image, code, x0, y0, x1, y1);
        }
    }
    if (func_00490660(t, (f32)(g->size + kern) * sx) == 0) {
        s32 c = t->next_code;
        if (code != 0xFF63 && !((u32)(c - 0x3001) < 2 || c == 0x300C || c == 0x3083 || c == 0x3085 ||
            c == 0x3087 || c == 0x3063 || c == 0xFF0D || c == 0x2E || c == 0x2C || c == 0x27)) {
            return 1;
        }
    }
    t->previous = 0;
    return 0;
}
