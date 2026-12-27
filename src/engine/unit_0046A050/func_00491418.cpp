/* Lays out and draws one string in a text box: after resetting the measured size (+0x3C/+0x40) it computes the glyph cell from the font (width/height byte at +0xD/+0xE times the scale at +0x28), the text width and the horizontal alignment from the flags at +0x64 (bits 2..3: 1 = centred, 2 = right-aligned inside the box width +0x60 - +0x58), then either places characters one by one (flags bits 0..1, func_00491028 / func_00491220), or lays out a normal line (func_00491380) and stores the resulting height; other boxes (+0x50 set) only call func_00490D08. The state at +0x44 is saved and restored around a temporary mode switch (func_00491EB0 / func_004924B8) when the caller passed t0 == 0 and +0x7C is clear. Reading of the flag bits is inferred from the arithmetic; their names are not known. */
#include "text_state.h"

extern int D_00624988;
extern "C" int func_00490BF8(const char *) throw();
extern "C" void func_00490D08(TextState *self, const char *text, s32 measureOnly) throw();
extern "C" void func_00491028(TextState *self, const char *text, __builtin_va_list args, int count, int formatted, int measureOnly, f32 step) throw();
extern "C" void func_00491220(TextState *self, const char *text, __builtin_va_list args, int formatted, int measureOnly, f32 lineAdvance) throw();
extern "C" void func_00491380(TextState *self, const char *text, __builtin_va_list args, s32 formatted, s32 measureOnly) throw();
extern "C" int func_00491AC0(Font *) throw();
extern "C" void func_00491EB0(void);
extern "C" void func_00491F98(void);
extern "C" void func_004924B8(void);

extern "C" void func_00491418(TextState *textBox, const char *text, __builtin_va_list args, int formatted, int measureOnly)
{
    textBox->text_width = 0.0f;
    int savedState = textBox->color;
    textBox->text_height = 0.0f;
    int currentState = savedState;
    int stateLock = textBox->locked;
    if (measureOnly == 0) {
        if (stateLock == 0) {
            func_00491EB0();
            currentState = textBox->color;
        }
    }
    D_00624988 = currentState;
    func_00491F98();
    if (textBox->aligned != 0) {
        int glyphCount = textBox->wrap == 0 ? 1 : func_00490BF8(text);
        Font *font = textBox->font;
        f32 glyphCountF = (f32)glyphCount;
        f32 scale = textBox->scale_y;
        f32 cellWidth = (f32)font->line_height * scale;
        f32 cellHeight = (f32)font->baseline * scale;
        int flags = textBox->align_flags;
        f32 textWidth = cellWidth * glyphCountF;
        textBox->text_height = textWidth;
        if ((flags & 0xC) != 0) {
            f32 boxWidth = textBox->bottom - textBox->top;
            int hAlign = (flags >> 2) & 3;
            if (hAlign == 1) {
                textBox->y = cellHeight + (boxWidth - textWidth) * 0.5f;
            } else if (hAlign == 2) {
                textBox->y = cellHeight + (boxWidth - textWidth);
            }
        } else {
            textBox->y = cellHeight;
        }
        if ((flags & 3) != 0) {
            if (textBox->wrap != 0)
                func_00491028(textBox, text, args, glyphCount, formatted, measureOnly, cellWidth);
            else
                func_00491220(textBox, text, args, formatted, measureOnly, cellWidth);
        } else {
            textBox->x = 0.0f;
            func_00491380(textBox, text, args, formatted, measureOnly);
            int lineHeight = func_00491AC0(textBox->font);
            textBox->text_width = textBox->x - (f32)(lineHeight / 2) * textBox->scale_x;
        }
    } else if (textBox->word_wrap != 0) {
        if (formatted == 0)
            func_00490D08(textBox, text, measureOnly);
    } else {
        f32 oldY = textBox->y;
        func_00491380(textBox, text, args, formatted, measureOnly);
        textBox->text_height = textBox->y - oldY;
        textBox->text_width = textBox->right - textBox->left;
    }
    if (measureOnly == 0) {
        if (stateLock == 0)
            func_004924B8();
    }
    textBox->previous = 0;
    if (measureOnly == 0)
        textBox->color = savedState;
}
