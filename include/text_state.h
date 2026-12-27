#ifndef TEXT_STATE_H
#define TEXT_STATE_H

/* State of the text renderer (0x490000-0x4942xx) and the callbacks it passes around. Field names are inferred from the
 * functions that use them; the end of TextState is not known, so only offsets are checked. C and C++. */
#include "types.h"

typedef struct FontGlyph {
    s8 offset_x;            /* 0x00 */
    s8 offset_y;            /* 0x01 */
    u8 width;               /* 0x02 */
    u8 height;              /* 0x03 */
    u8 advance;             /* 0x04 */
    char pad5[3];
    u16 u;                  /* 0x08 */
    u16 v;                  /* 0x0A */
    const s8 *left_gap;     /* 0x0C: empty pixels before the glyph, one signed byte per row */
    const s8 *right_gap;    /* 0x10: empty pixels after the glyph, one signed byte per row */
} FontGlyph;

typedef struct Font {
    const char *name;       /* 0x00 */
    FontGlyph *glyphs;      /* 0x04 */
    u16 first_code;         /* 0x08 */
    u16 last_code;          /* 0x0A */
    char padC[1];
    u8 line_height;         /* 0x0D */
    s8 baseline;            /* 0x0E */
    u8 row_count;           /* 0x0F: rows in the gap profiles */
    u8 wide_width;          /* 0x10 */
    u8 wide_height;         /* 0x11 */
    s8 wide_offset_x;       /* 0x12 */
    s8 wide_offset_y;       /* 0x13 */
    u8 size;                /* 0x14 */
    u8 kerning;             /* 0x15 */
    char pad16[6];
    struct FontImage *image; /* 0x1C */
} Font;

/* Image that wide characters (codes from 0x300 up) are rendered into. */
typedef struct WideImage {
    char pad0[0xC];
    u16 width;              /* 0x0C */
    u16 height;             /* 0x0E */
} WideImage;

/* Per-line state of the word wrapping (func_00490D08). */
typedef struct TextLine {
    s32 position;           /* 0x84: offset of the next character */
    s32 word_count;         /* 0x88 */
    f32 space_width;        /* 0x8C */
    s32 break_position;     /* 0x90: offset of the last break, -1 if none */
    f32 break_width;        /* 0x94 */
    s32 hard_break;         /* 0x98: the line ended at a '\n' */
    s32 char_bytes;         /* 0x9C: byte length of the character being drawn */
} TextLine;

typedef struct TextState {
    char pad0[0x14];
    Font *font;             /* 0x14 */
    WideImage *image;       /* 0x18 */
    f32 clip_width;         /* 0x1C */
    f32 clip_height;        /* 0x20 */
    f32 scale_x;            /* 0x24 */
    f32 scale_y;            /* 0x28 */
    char pad2C[4];
    f32 x;                  /* 0x30 */
    f32 y;                  /* 0x34 */
    f32 cached_width;       /* 0x38 */
    f32 text_width;         /* 0x3C */
    f32 text_height;        /* 0x40 */
    s32 color;              /* 0x44 */
    s32 shadow_color;       /* 0x48 */
    s32 aligned;            /* 0x4C */
    s32 word_wrap;          /* 0x50 */
    f32 left;               /* 0x54 */
    f32 top;                /* 0x58 */
    f32 right;              /* 0x5C */
    f32 bottom;             /* 0x60 */
    u32 align_flags;        /* 0x64 */
    s32 wrap;               /* 0x68 */
    s32 proportional;       /* 0x6C */
    f32 shadow;             /* 0x70 */
    s32 escapes_enabled;    /* 0x74 */
    FontGlyph *previous;    /* 0x78 */
    s32 locked;             /* 0x7C */
    void *callback;         /* 0x80 */
    TextLine line;          /* 0x84 */
    s32 next_code;          /* 0xA0 */
} TextState;

/* Handles one character; nonzero stops the text. `out` is the output buffer of the formatter func_00493C70, null when
 * drawing. */
typedef s32 (*DrawChar)(s32 code, char *out, TextState *state);
/* Draws the rectangle of a font glyph, or of a wide character's image. */
typedef void (*DrawGlyph)(Font *font, f32 x0, f32 y0, f32 x1, f32 y1, s32 u0, s32 v0, s32 u1, s32 v1);
typedef void (*DrawWide)(WideImage *image, s32 code, f32 x0, f32 y0, f32 x1, f32 y1);

typedef char FontGlyph_size_check[sizeof(FontGlyph) == 0x14 ? 1 : -1];
typedef char TextLine_size_check[sizeof(TextLine) == 0x1C ? 1 : -1];
typedef char TextState_line_check[(u32)&((TextState *)0)->line == 0x84 ? 1 : -1];
typedef char TextState_next_check[(u32)&((TextState *)0)->next_code == 0xA0 ? 1 : -1];

#ifdef __cplusplus
extern "C" {
#endif
/* The width of a text; 0 when wrapping is on. The first formats its text, the second takes it as it is. */
f32 func_00490A98(TextState *self, const char *format, ...);
f32 func_00490B38(TextState *self, const char *text);
/* Moves x on by `advance`. Returns 1 while it stays left of the right edge or the text is aligned, else 0. */
s32 func_00490660(TextState *self, f32 advance);
#ifdef __cplusplus
}
#endif

#endif
