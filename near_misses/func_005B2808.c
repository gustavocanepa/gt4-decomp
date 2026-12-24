/* compiler: ee-gcc2.9-991111 */
/* D309 ruling: mixed access + non-sequential (arg before func) as written; the consistent sequential
 * form is 9 of 40: work/r406/clean_005B2808_9.c. */
/* NOT MATCHING: 2 of 40 instructions differ. Not part of the build.
 *
 * Sony SDK hook setter (ee-gcc 2.9): under the 0x1B lock, initialises once (D_0065833C), swaps the
 * handler and argument stored at D_00889A40 and records $gp at D_00889A80 for the callback, then
 * returns the previous handler. Retail stores $gp in the beqz delay slot after the handler store;
 * reorg never puts an asm insn in a delay slot, so here the gp store comes first and the handler
 * store fills the slot. Retail most likely used a global register variable for $gp, which
 * tools/asm_policy.py does not allow. All orders of the three stores, a volatile asm and other
 * D_00889A40 access forms were tried earlier (2 or 16). */
typedef void (*Handler)(void *);
struct Hook { Handler func; void *arg; };
extern struct Hook D_00889A40;
extern int D_00889A80;
extern int D_0065833C;
void func_005B27C8(int);
void func_005B27F8(void);
void func_005B28F0(void);
int func_005B72A8(void);
void func_005B72F8(void);
Handler func_005B2808(Handler func, void *arg) {
    struct Hook *h = &D_00889A40;
    Handler old;
    int r;
    func_005B27C8(0x1B);
    if (D_0065833C == 0) func_005B28F0();
    r = func_005B72A8();
    old = D_00889A40.func;
    h->arg = arg;
    D_00889A40.func = func;
    asm("sw $gp, %0" : "=m"(D_00889A80));
    if (r) func_005B72F8();
    func_005B27F8();
    return old;
}
