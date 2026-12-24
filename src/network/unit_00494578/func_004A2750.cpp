/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spr.h"
typedef unsigned long u64;

/* GS TEST register image (alpha test fields) and the dirty mask, kept in the scratchpad. */
struct GsTest {
    u64 ate : 1;
    u64 atst : 3;
    u64 aref : 8;
    u64 afail : 2;
    u64 date : 1;
    u64 datm : 1;
    u64 zte : 1;
    u64 ztst : 2;
    u64 pad : 45;
};
struct Spr { char pad[0x1A0]; GsTest test; char pad1A8[0x30]; u64 dirty; };

static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float minf(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

/* Sets the alpha-test method and reference: aref is scaled by 128 (PS2 alpha 1.0 = 0x80) and clamped to 0..255. */
extern "C" void func_004A2750(unsigned method, float aref)
{
    Spr *p = (Spr *)spr_base();
    p->test.atst = method;
    aref *= 128.0f;
    aref = maxf(aref, 0.0f);
    aref = minf(aref, 255.0f);
    int ref = (int)aref;
    p->test.aref = ref;
    p->dirty |= 0x400040UL;
}
