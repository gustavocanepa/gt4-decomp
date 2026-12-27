/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Word-wrapped text layout: lays out `text` line by line inside [left, right].
 *
 * For every line it first measures (func_004940E8 with the measure callback func_00493408,
 * nested): when the text does not fit and the line was not ended by an explicit '\n', the
 * remaining width is spread over the line's gaps (func_00490FC8). Then the line is drawn
 * (draw callback func_004933E0); a fully drawn text ends the layout, otherwise the spaces after
 * the break and, for a hard break, one '\n' are skipped and the cursor moves down a line
 * (func_004906C8 with the line height from func_00490830).
 *
 * The text is copied into an alloca buffer first; the '\n' test before the break looks at the
 * original string. Layout of the context as used by the neighbouring functions
 * (func_00491028, func_00490B38, func_004906C8).
 */
#include "text_state.h"

static inline void resetLine(TextLine *line)
{
    line->position = 0;
    line->word_count = 0;
    line->space_width = 0.0f;
    line->break_position = -1;
    line->break_width = 0.0f;
    line->hard_break = 0;
    line->char_bytes = 1;
}

extern "C" s32 func_0057F260(const char *s);                  /* strlen */
extern "C" char *func_005A609C(char *dst, const char *src);   /* strcpy */
extern "C" s32 func_00491AC0(Font *font);
extern "C" s32 func_004940E8(TextState *self, DrawChar draw, s32 nested, const char *text);
extern "C" s32 func_00493408(s32 code, char *out, TextState *state);  /* measure callback */
extern "C" s32 func_004933E0(s32 code, char *out, TextState *state);  /* draw callback */
extern "C" f32 func_00490640(TextState *self) throw();
extern "C" void func_00490FC8(TextLine *line, f32 avail, f32 height);
extern "C" f32 func_00490830(TextState *self);
extern "C" s32 func_004906C8(TextState *self, f32 step);

extern "C" void func_00490D08(TextState *self, const char *text, s32)
{
    resetLine(&self->line);
    s32 done = 0;
    self->y = (f32)self->font->baseline * self->scale_y;
    s32 len = func_0057F260(text);
    char *buf = (char *)__builtin_alloca(len + 1);
    func_005A609C(buf, text);
    TextLine *line = &self->line;
    for (;;) {
        s32 pos = self->line.position;
        if (pos == len) break;
        char *p = buf + pos;

        /* measure the line */
        self->line.word_count = 0;
        self->line.space_width = (f32)func_00491AC0(self->font);
        self->line.break_position = -1;
        self->line.break_width = 0.0f;
        self->line.hard_break = 0;
        if (func_004940E8(self, func_00493408, 1, p) < 0) {
            s32 prev = self->line.position - 1;
            if (text[prev] != '\n') {
                f32 avail = self->right - self->left - func_00490640(self);
                func_00490FC8(line, avail, (f32)func_00491AC0(self->font));
            }
        } else {
            self->line.break_position = -1;
        }

        /* draw it */
        self->line.position = pos;
        self->x = 0.0f;
        if (func_004940E8(self, func_004933E0, 0, p) < 0) {
            for (;;) {
                s32 q = self->line.position;
                if (q < len && buf[q] == ' ') self->line.position = q + 1;
                else break;
            }
            self->x = 0.0f;
            if (self->line.hard_break && self->line.position < len && buf[self->line.position] == '\n') self->line.position++;
            func_004906C8(self, func_00490830(self));
            self->previous = 0;
        } else {
            done = 1;
        }
        if (done) break;
    }
}
