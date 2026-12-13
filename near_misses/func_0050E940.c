/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 10 of 36 instructions differ. Not part of the build.
 *
 * Starts a request on the connection object: clears busy, checks the two state globals (-15/-16),
 * publishes the buffer, callback, parameter and size, then func_0050B460(1, 0xA7, 0xCC, o) gives
 * -5 on failure. Retail loads o->size before the callback/parameter stores and issues those two
 * stores just before the jal; here they follow the buffer store. All 24 orders of the four stores,
 * size/buffer locals (13-15; a size local read after the buffer store gives retail's insn order
 * but shifts every t-register by one), profiles and the permuter were tried: see the diary. */
struct Obj { char pad0[0xAC]; char *buf; int size; char padB4[0x14]; char busy; };
extern int D_0064A308;
extern int D_0064A30C;
extern char *D_006D622C;
extern int D_006D6230;
extern void *D_008A0560;
extern void *D_008A0338;
int func_0050B460(int, int, int, struct Obj *);
int func_0050E940(struct Obj *o, void *cb, void *param) {
    o->busy = 0;
    if (D_0064A308 != 1) return -15;
    if (D_0064A30C == 0) return -16;
    D_006D622C = o->buf;
    D_008A0560 = cb;
    D_008A0338 = param;
    D_006D6230 = o->size;
    return func_0050B460(1, 0xA7, 0xCC, o) ? -5 : 0;
}
