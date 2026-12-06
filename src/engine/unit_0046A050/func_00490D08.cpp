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
typedef int s32;
typedef float f32;

struct Font {
    char pad0[0xE];
    signed char height;
};

/* Per-line layout state. */
struct Line {
    void reset()
    {
        pos = 0;
        count = 0;
        spacing = 0.0f;
        last = -1;
        width = 0.0f;
        brk = 0;
        first = 1;
    }
    s32 pos;      /* 0x84: offset of the next character */
    s32 count;    /* 0x88: words on the line */
    f32 spacing;  /* 0x8C: gap between words */
    s32 last;     /* 0x90: offset of the last break, -1 if none */
    f32 width;    /* 0x94 */
    s32 brk;      /* 0x98: the line ended at a hard break */
    s32 first;    /* 0x9C */
};

struct TextLayout {
    char pad0[0x14];
    Font *font;
    char pad18[0x28 - 0x18];
    f32 scale;
    char pad2c[0x30 - 0x2C];
    s32 result;   /* 0x30: cleared before each pass */
    f32 y;        /* 0x34: cursor height */
    char pad38[0x54 - 0x38];
    f32 left;
    char pad58[0x5C - 0x58];
    f32 right;
    char pad60[0x78 - 0x60];
    s32 state;
    char pad7c[0x84 - 0x7C];
    Line line;
};

typedef s32 (*DrawChar)(s32, s32, s32);
extern "C" s32 func_0057F260(const char *s);                  /* strlen */
extern "C" char *func_005A609C(char *dst, const char *src);   /* strcpy */
extern "C" s32 func_00491AC0(Font *font);
extern "C" s32 func_004940E8(TextLayout *self, DrawChar draw, s32 nested, const char *text);
extern "C" s32 func_00493408(s32, s32, s32);                  /* measure callback */
extern "C" s32 func_004933E0(s32, s32, s32);                  /* draw callback */
extern "C" f32 func_00490640(TextLayout *self) throw();
extern "C" void func_00490FC8(Line *line, f32 avail, f32 height);
extern "C" f32 func_00490830(TextLayout *self);
extern "C" s32 func_004906C8(TextLayout *self, f32 step);

extern "C" void func_00490D08(TextLayout *self, const char *text)
{
    self->line.reset();
    s32 done = 0;
    self->y = (f32)self->font->height * self->scale;
    s32 len = func_0057F260(text);
    char *buf = (char *)__builtin_alloca(len + 1);
    func_005A609C(buf, text);
    Line *line = &self->line;
    for (;;) {
        s32 pos = self->line.pos;
        if (pos == len) break;
        char *p = buf + pos;

        /* measure the line */
        self->line.count = 0;
        self->line.spacing = (f32)func_00491AC0(self->font);
        self->line.last = -1;
        self->line.width = 0.0f;
        self->line.brk = 0;
        if (func_004940E8(self, func_00493408, 1, p) < 0) {
            s32 prev = self->line.pos - 1;
            if (text[prev] != '\n') {
                f32 avail = self->right - self->left - func_00490640(self);
                func_00490FC8(line, avail, (f32)func_00491AC0(self->font));
            }
        } else {
            self->line.last = -1;
        }

        /* draw it */
        self->line.pos = pos;
        self->result = 0;
        if (func_004940E8(self, func_004933E0, 0, p) < 0) {
            for (;;) {
                s32 q = self->line.pos;
                if (q < len && buf[q] == ' ') self->line.pos = q + 1;
                else break;
            }
            self->result = 0;
            if (self->line.brk && self->line.pos < len && buf[self->line.pos] == '\n') self->line.pos++;
            func_004906C8(self, func_00490830(self));
            self->state = 0;
        } else {
            done = 1;
        }
        if (done) break;
    }
}
