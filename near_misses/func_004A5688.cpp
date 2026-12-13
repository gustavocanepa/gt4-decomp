/* compiler: ee-gcc2.96-nsa-as2004 */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (POP do-while macros with temporaries that fix load/store order). Rewritten naturally it is 157 of 198 instructions off. Not part of the build. */
/* pglPopAttrib: pops the attribute groups that pglPushAttrib saved on the byte stack at D_00628DC0 back into the
 * scratchpad graphics state (spr_base()), one group per bit of the saved mask, and re-applies each restored group
 * through its update call. Every pop is a do { } while (0) macro, which keeps the original's one-copy-at-a-time
 * order; 4/8/16-byte fields go through packed structs (unaligned loads/stores), and byte fields go through a u64
 * temporary of a signed char for the original's lb/andi/sb. */
#include "spr.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
struct __attribute__((packed)) P32 { u32 v; };
struct __attribute__((packed)) P64 { u64 v; };
struct B20 { char b[20]; };
struct B24 { char b[24]; };
struct State {
    char pad0[7]; u8 b7;
    char pad8[2]; u8 bA;
    char padB[0x138 - 0xB]; char d138[8];
    char pad140[0x150 - 0x140]; char d150[8];
    char pad158[0x188 - 0x158]; char d188[8];
    char pad190[0x1D8 - 0x190]; u64 flags;
    char pad1E0[0x22C - 0x1E0]; char w22C[4];
    char pad230[0x234 - 0x230]; char w234[4]; char w238[4]; char w23C[4];
    char pad240[0x24C - 0x240]; B20 b24C; B20 b260;
    char pad274[0x288 - 0x274]; char d288[8]; char d290[8]; char d298[8]; char d2A0[8];
    B24 b2A8; u8 pad2C0; u8 b2C1;
    char pad2C2[0x2D4 - 0x2C2]; u8 b2D4; u8 b2D5;
    char pad2D6[2]; float f2D8; float f2DC;
};
#define POP32(d) do { sp -= 4; ((P32 *)(d))->v = ((P32 *)sp)->v; } while (0)
#define POP64(d) do { sp -= 8; ((P64 *)(d))->v = ((P64 *)sp)->v; } while (0)
#define POP8(d) do { sp -= 1; u64 _v = *(signed char *)sp; (d) = _v; } while (0)
#define POP16(d0, d1) do { sp -= 16; u64 _a = ((P64 *)sp)[0].v; u64 _b = ((P64 *)sp)[1].v; ((P64 *)(d0))->v = _a; ((P64 *)(d1))->v = _b; } while (0)
#define POPB(d, T) do { sp -= sizeof(T); (d) = *(T *)sp; } while (0)
extern char *D_00628DC0;
extern "C" void func_004A2558(State *);
extern "C" void func_004A2BC8(State *);
extern "C" void func_004A2590(State *);
extern "C" void func_004A2D60(State *);
extern "C" void func_004A2E98(State *);
extern "C" void func_004A1638(int);
extern "C" void func_004AB040(int);
extern "C" void func_004A40B0(float, float);
extern "C" void func_004A5688(void)
{
    char *sp = D_00628DC0;
    State *s = (State *)spr_base();
    sp -= 4;
    u32 mask = ((P32 *)sp)->v;
    if (mask & 4) {
        POP32(s->w22C);
        POPB(s->b24C, B20);
    }
    if (mask & 1) {
        POPB(s->b260, B20);
        POP8(s->b7);
        POP8(s->b2C1);
        POPB(s->b2A8, B24);
        POP64(s->d150);
        func_004A2558(s);
        func_004A2BC8(s);
        s->flags |= 0x4000000000ULL;
    }
    if (mask & 2) {
        POP8(s->b2D4);
        POP8(s->b2D5);
        POP32(s->w23C);
        POP64(s->d188);
        s->flags |= 0x80008;
        func_004A2590(s);
        if (s->b2D5) func_004A1638(5);
        else func_004AB040(5);
    }
    if (mask & 0x80) {
        POP32(s->w238);
        POP32(s->w234);
        POP16(s->d288, s->d290);
        func_004A2D60(s);
        func_004A2590(s);
    }
    if (mask & 0x800) {
        POP16(s->d298, s->d2A0);
        POP8(s->bA);
    }
    if (mask & 0x881) func_004A2E98(s);
    if (mask & 0x40) {
        POP64(s->d138);
        POP32(&s->f2DC);
        POP32(&s->f2D8);
        func_004A40B0(s->f2D8, s->f2DC);
        s->flags |= 0x800000000ULL;
    }
    D_00628DC0 = sp;
}
