/* compiler: ee-gcc2.96-nsa-as2004 */
/* Counterpart of pglPushAttrib (a medium-confidence GT HD name): takes the attribute groups that function
 * saved off a byte stack and puts them back into the graphics state in the scratchpad at 0x70002000.
 *
 * D_00628DC0 is the top of the stack. func_0049FFA0 points it at D_00628DC8, 0x1000 bytes that end at the DMA
 * channel table. The stack grows up and is packed, so any value on it can be unaligned. The mask is on top, one
 * bit per saved group. pglPushAttrib pushes the groups 0x40, 0x800, 0x80, 2, 1, 4 and then the mask; this
 * function takes them off in exactly the reverse order, value by value (153 bytes when all groups are saved).
 * A restored group is followed by the update call or dirty flags it needs, and the new top is stored last.
 * Neither function checks the stack's bounds. Field and type names are inferred. */
#include "spr.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

struct __attribute__((packed)) Unaligned32 { u32 v; };
struct __attribute__((packed)) Unaligned64 { u64 v; };

struct __attribute__((packed)) Block24C { float f[5]; };
struct __attribute__((packed)) Frame { u16 base; u8 bufferWidth, format; int width, height; u16 originX, originY; int f10; };
struct Rect { int x, y, w, h; };
struct __attribute__((packed)) TexCoord { float scaleX, scaleY, offsetX, offsetY, x, y; };

struct State {
    char pad0[7]; u8 enable7;
    char pad8[2]; u8 scissorEnable;
    char padB[0x138 - 0xB]; u64 reg138;
    char pad140[0x150 - 0x140]; u64 reg150;
    char pad158[0x188 - 0x158]; u64 reg188;
    char pad190[0x1D8 - 0x190]; u64 dirty;
    char pad1E0[0x22C - 0x1E0]; float f22C;
    char pad230[0x234 - 0x230]; float f234, f238, f23C;
    char pad240[0x24C - 0x240]; Block24C block24C;
    Frame frame;
    char pad274[0x288 - 0x274]; Rect viewport; Rect scissor;
    TexCoord texCoord; char pad2C0; u8 b2C1;
    char pad2C2[0x2D4 - 0x2C2]; u8 flag2D4; u8 enable2D5;
    char pad2D6[2]; float f2D8, f2DC;
};

typedef char FrameSizeCheck[sizeof(Frame) == 0x14 ? 1 : -1];
typedef char TexCoordSizeCheck[sizeof(TexCoord) == 0x18 ? 1 : -1];
typedef char StateFrameCheck[(unsigned)&((State *)0)->frame == 0x260 ? 1 : -1];
typedef char StateTexCoordCheck[(unsigned)&((State *)0)->texCoord == 0x2A8 ? 1 : -1];
typedef char StateSizeCheck[sizeof(State) == 0x2E0 ? 1 : -1];

/* Each macro takes one value off the stack: step the stack pointer down, then copy the value out. The
 * grouping and the macros are inferred, not known from the original.
 *
 * POP8: the original restores all five bytes with lb, andi 0xFF, sb. That fits a signed byte passing through a
 * wider value before it is narrowed to the field, but does not prove the type of that value. `long` (64 bits on
 * the EE) is inferred. */
#define POP8(dst) \
    do { \
        sp -= 1; \
        long value = *(signed char *)sp; \
        (dst) = value; \
    } while (0)
#define POP32(dst) \
    do { \
        sp -= 4; \
        ((Unaligned32 *)&(dst))->v = ((Unaligned32 *)sp)->v; \
    } while (0)
#define POP64(dst) \
    do { \
        sp -= 8; \
        ((Unaligned64 *)&(dst))->v = ((Unaligned64 *)sp)->v; \
    } while (0)
#define POP128(dst) \
    do { \
        sp -= 16; \
        u64 lo = ((Unaligned64 *)sp)[0].v; \
        u64 hi = ((Unaligned64 *)sp)[1].v; \
        ((Unaligned64 *)&(dst))[0].v = lo; \
        ((Unaligned64 *)&(dst))[1].v = hi; \
    } while (0)
#define POP_BLOCK(dst) \
    do { \
        sp -= sizeof(dst); \
        (dst) = *(__typeof__(dst) *)sp; \
    } while (0)

extern char *D_00628DC0;
extern "C" void func_004A1638(u32);
extern "C" void func_004A2558(State *);
extern "C" void func_004A2590(State *);
extern "C" void func_004A2BC8(State *);
extern "C" void func_004A2D60(State *);
extern "C" void func_004A2E98(State *);
extern "C" void func_004A40B0(float, float);
extern "C" void func_004AB040(u32);

extern "C" void func_004A5688(void)
{
    char *sp = D_00628DC0;
    State *s = (State *)spr_base();
    u32 mask;

    sp -= 4;
    mask = ((Unaligned32 *)sp)->v;
    if (mask & 4) {
        POP32(s->f22C);
        POP_BLOCK(s->block24C);
    }
    if (mask & 1) {
        POP_BLOCK(s->frame);
        POP8(s->enable7);
        POP8(s->b2C1);
        POP_BLOCK(s->texCoord);
        POP64(s->reg150);
        func_004A2558(s);
        func_004A2BC8(s);
        s->dirty |= 0x4000000000ULL;
    }
    if (mask & 2) {
        POP8(s->flag2D4);
        POP8(s->enable2D5);
        POP32(s->f23C);
        POP64(s->reg188);
        s->dirty |= 0x80008;
        func_004A2590(s);
        if (s->enable2D5)
            func_004A1638(5);
        else
            func_004AB040(5);
    }
    if (mask & 0x80) {
        POP32(s->f238);
        POP32(s->f234);
        POP128(s->viewport);
        func_004A2D60(s);
        func_004A2590(s);
    }
    if (mask & 0x800) {
        POP128(s->scissor);
        POP8(s->scissorEnable);
    }
    if (mask & 0x881)
        func_004A2E98(s);
    if (mask & 0x40) {
        POP64(s->reg138);
        POP32(s->f2DC);
        POP32(s->f2D8);
        func_004A40B0(s->f2D8, s->f2DC);
        s->dirty |= 0x800000000ULL;
    }
    D_00628DC0 = sp;
}
