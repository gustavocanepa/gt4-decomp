/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 8 of 42 instructions differ. Not part of the build.
 * Run each registered interrupt/exit handler with its own module $gp, then restore the caller's.
 * Left: register choice only. Retail keeps data in $s3 and the saved gp in $s2 (here swapped),
 * and loads the handler into $a2 (here $v0). Declaration order, gp read position, handler local,
 * prototypes, 2.9 profiles and a 7-minute permuter run do not move either. */
struct Entry { int (*handler)(void *, int); int arg; void *gp; int pad; };
extern struct Entry D_0088C348[];
extern struct Entry *D_00659310;
extern int D_00659314;

static inline void *GetGp(void)
{
    void *gp;
    __asm__ volatile ("daddu %0,$28,$0" : "=r" (gp));
    return gp;
}

static inline void *SetGp(void *gp)
{
    void *old = GetGp();
    __asm__ volatile ("daddu $28,%0,$0" : : "r" (gp) : "memory");
    return old;
}

void *func_005B94A0(int kind, void *data)
{
    struct Entry *table;
    int count, i;
    void *gp;

    if (kind) {
        table = D_0088C348;
        count = 32;
    } else {
        table = D_00659310;
        count = D_00659314;
    }
    gp = GetGp();
    for (i = 0; i < count; i++) {
        if (table[i].handler) {
            SetGp(table[i].gp);
            table[i].handler(data, table[i].arg);
        }
    }
    return SetGp(gp);
}
