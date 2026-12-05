/* compiler: ee-gcc2.9-991111 */
/* Resets a module's import stubs (sibling of func_00586AE0, which validates them). Clears the
   "linked" flag and state, writes the module's trampoline (lui/ori $v0 with the module address,
   then a jump to func_0058B3E0), and points every stub (a pair of words whose second word is a
   'j') back at it: "j trampoline; addiu $v1, $zero, index", or a break 0x4D when the module has no
   trampoline. Every patched word is written twice, through the cached address and through its
   uncached (KSEG1) alias. The stores go through volatile pointers; the reads do not. */
typedef unsigned int u32;
typedef unsigned short u16;
struct Module {
    int p0; int p4; int state; int pc; int p10; u16 p14; u16 flags;
    u32 *stubs; u32 *tramp;
};
extern void func_0058B3E0(void);
#define VOL(p) ((volatile u32 *)(p))
#define UNCACHED(p) ((volatile u32 *)(((u32)(p) & 0x0FFFFFFF) | 0x20000000))
void func_005869A8(struct Module *m)
{
    u32 *t;
    u32 *p;
    volatile u32 *u;
    u32 a, b, c;
    m->flags &= ~2;
    t = m->tramp;
    m->state = 0;
    p = m->stubs;
    if (t) {
        VOL(t)[0] = a = 0x3C020000 | ((u32)m >> 16);
        VOL(t)[1] = b = 0x34420000 | ((u32)m & 0xFFFF);
        VOL(t)[2] = c = 0x08000000 | (((u32)func_0058B3E0 >> 2) & 0x03FFFFFF);
        VOL(t)[3] = 0;
        u = UNCACHED(t);
        u[0] = a;
        u[1] = b;
        u[2] = c;
        u[3] = 0;
    }
    while (p[0] && (p[1] >> 26) == 9) {
        if (t) {
            volatile u32 *q = UNCACHED(p);
            u32 j = 0x08000000 | (((u32)t >> 2) & 0x03FFFFFF);
            u32 w;
            VOL(p)[0] = j;
            w = 0x24030000 | *(u16 *)&p[1];
            VOL(p)[1] = w;
            q[0] = j;
            q[1] = w;
        } else {
            volatile u32 *q = UNCACHED(p);
            VOL(p)[0] = 0x4D;
            q[0] = 0x4D;
        }
        p += 2;
    }
}
