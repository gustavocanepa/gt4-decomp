/* compiler: ee-gcc2.9-991111 */
/* Timer 0 compare interrupt: runs every expired counter's handler, then
 * re-arms the compare register for the earliest one left. */
typedef unsigned long u64;
struct Timer {
    struct Timer *next;
    struct Timer *prev;
    int id;
    int flags;
    u64 base;
    u64 total;
    u64 schedule;
    u64 (*handler)(int, u64, u64, void *, void *);
    void *gp;
    void *common;
    int pad;
};
struct TimerCtl {
    u64 high;
    int handler_id;
    int unknownC;
    volatile int used;
    struct Timer *volatile free;
    struct Timer *volatile head;
    volatile int current;
};
extern struct TimerCtl D_006592F0;
extern void func_005B7B98(unsigned);
extern void func_005B7F08(u64);
extern void func_005B8098(struct Timer *);
extern struct Timer *func_005B8120(struct Timer *);

#define T0_COUNT (*(volatile unsigned *)0x10001000)
#define T0_MODE (*(volatile unsigned *)0x10001010)

static inline u64 system_time(void) {
    unsigned count = T0_COUNT;
    unsigned mode = T0_MODE;
    if (mode & 0x800) {
        D_006592F0.high = *(volatile u64 *)&D_006592F0.high + 1;
        func_005B7B98(mode & ~0x400);
        count = T0_COUNT;
    }
    return ((*(volatile u64 *)&D_006592F0.high << 16) | count) << ((mode & 3) * 4);
}

int func_005B8158(int cause, void *arg, void *pc) {
    struct Timer *t;
    struct Timer *next;
    u64 now;
    u64 r;
    int handle;
    if (T0_MODE & 0x400) {
        for (t = D_006592F0.head; t != 0; t = next) {
            u64 target = t->schedule + t->base - t->total;
            now = system_time();
            if (now < target)
                break;
            next = func_005B8120(t);
            handle = ((int)t << 4) | t->id;
            D_006592F0.current = handle;
            now = now + t->total - t->base;
            __asm__ volatile("lw $28, %0" : : "m"(t->gp));
            r = t->handler(((int)t << 4) | t->id, t->schedule, now, t->common, pc);
            if (r == 0) {
                t->flags &= 0xFFFFFFFDU;
            } else if (r == (u64)-1) {
                t->id = 0;
                t->flags = 0;
                {
                    struct Timer *previous = D_006592F0.free;
                    int remaining = D_006592F0.used - 1;
                    t->next = previous;
                    D_006592F0.free = t;
                    D_006592F0.used = remaining;
                }
            } else {
                if (r < 0x3999)
                    r = 0x3999;
                t->schedule += r;
                func_005B8098(t);
            }
        }
    }
    D_006592F0.current = -1;
    func_005B7F08(system_time());
    system_time();
    __asm__ volatile("sync");
    __asm__ volatile("ei");
    return 0;
}
