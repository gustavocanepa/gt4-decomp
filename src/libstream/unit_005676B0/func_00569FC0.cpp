/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;
typedef float f32;

/* Decoder context: a 0x4070-byte block whose tail is carved into 16-byte aligned work buffers
   (the bump cursor is `cur`). Field names are provisional. */
struct Config { s32 count, divisor, width, slots, x10, x14; char pad18[0xC]; char x24[0x40]; s32 x64; };
struct Ring { s32 x0; };
struct Slot { s32 used; char pad[0x10]; };
struct Ctx {
    Config **owner;
    s32 x4, x8, count, divisor, perStep, size18, width, slots, x24, x28, x2C;
    s16 x30;
    char *cur;
    s32 *a, *aEnd, *b, *bEnd;
    char *c48, *c4C, *c50, *c54, *c58, *c5C, *c60;
    s32 x64;
    char pad68[2];
    s16 x6A, x6C, x6E;
    s32 x70, x74;
    char *x78;
    s32 x7C, x80;
    Ring *ring;
    char pad88[0x1CC - 0x88];
    void (*handler)(void);
    s32 x1D0;
    char pad1D4[8];
    f32 x1DC, x1E0, x1E4;
    s32 x1E8, x1EC;
    char data[1];
};
extern "C" Ctx *func_00567EC0(s32 size);
extern "C" void func_0056E490(Ring *ring);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void func_00568030(void);

static inline char *align16(char *p) { return p + ((0x10 - (s32)p) & 0xF); }
#define TAKE(p, size) ((p)->cur = align16((p)->cur) + (unsigned)(size), (p)->cur - (unsigned)(size))

extern "C" Ctx *func_00569FC0(Config **owner) {
    Config *cfg = *owner;
    Ctx *p = func_00567EC0(0x4070);
    p->cur = (char *)p + 0x1F0;
    p->x4 = p->x74 = 1;
    p->owner = owner;
    p->count = cfg->count;
    p->size18 = p->count * 3 / 2;
    p->perStep = cfg->count / cfg->divisor;
    p->divisor = cfg->divisor;
    p->width = cfg->width;
    p->slots = cfg->slots;
    p->x24 = cfg->x10;
    p->x28 = cfg->x14;
    p->x78 = cfg->x24;
    p->x7C = cfg->x64;
    p->x80 = 0;
    s32 n = p->slots * 4;
    p->a = (s32 *)TAKE(p, n);
    p->aEnd = (s32 *)((char *)p->a + n - p->size18 * 4);
    p->b = (s32 *)TAKE(p, n);
    p->bEnd = (s32 *)((char *)p->b + n - p->size18 * 4);
    func_005A48D8(p->a, 0, p->slots * 4);
    func_005A48D8(p->b, 0, p->slots * 4);
    p->c48 = TAKE(p, p->count * 4);
    s32 w2 = p->width * 2;
    p->c58 = TAKE(p, w2 + 2);
    p->c4C = TAKE(p, w2);
    p->c50 = TAKE(p, w2);
    p->c54 = TAKE(p, w2);
    p->c5C = TAKE(p, p->width * 20);
    char *cur = p->cur;
    cur += -(s32)cur & 7;
    p->ring = (Ring *)cur;
    p->cur = cur + 0xC;
    func_0056E490(p->ring);
    p->c60 = TAKE(p, p->perStep * 4);
    p->x64 = 0x28;
    p->x8 = 0;
    p->x6E = 0;
    p->x6C = 0;
    p->x6A = 0;
    p->x70 = 0;
    p->x30 = 0;
    p->x1D0 = 0;
    p->x2C = 0x1F40;
    p->handler = func_00568030;
    for (s32 i = 15; i >= 0; i--)
        ((Slot *)((char *)p + 0x8C))[i].used = 0;
    p->x1E8 = 0;
    p->x1DC = p->x1E0 = p->x1E4 = 0.0f;
    p->x1EC = 0;
    return p;
}
