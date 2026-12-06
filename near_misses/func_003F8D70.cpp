/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 7 of 169 instructions differ (5 when aligned). Not part of the build. */
/*
 * Per-frame check of a pylon (cone) course event, in the unit of func_003F8980/func_003F8AB0:
 * the object's state flags end the run (3 = flag 2, 5 = flag 4, 4 = flag 1); in course mode 1 a
 * time read by func_003F91F0 (scaled by 50) is added to the event clock (self+0xF898, /3 frames)
 * and handed to the course's virtual 6th method, which may record a split through func_00359C10;
 * otherwise the run finishes once every pylon is touched or func_003FA228..2B0 say so.
 *
 * What decides the shape: a switch on the mode (case 1, case 6, default); throw() on
 * func_003F8980 (plain beqz with the next test in the slot); `elapsed(now, start)` taking the
 * start time as an argument, so the 0x614 load precedes the divu and its trap stays after it;
 * the virtual entry, its function and the adjusted `this` read into locals before the
 * do { } while (0) that keeps `time = t - start` above the argument copies (so t dies in $a1 and
 * the divisor 3 shares $a3 with the 4th argument).
 *
 * Open: retail computes the adjusted `this` (addu $a0) before the divu; here it is combined into
 * the $a0 argument copy below the barrier and lands in the jalr delay slot, and the beqz after
 * the call becomes beql. A real C++ class with the vptr at 0x10140 and virtual calls gives the
 * retail order around the call and the plain beqz, but without the barrier t gets $t0 and an
 * extra copy (21 aligned).
 */
typedef unsigned char u8;
typedef unsigned int u32;
#define I(p,o) (*(int *)((u8 *)(p)+(o)))
#define S(p,o) (*(signed char *)((u8 *)(p)+(o)))

struct VE { short delta; short index; int (*fn)(...); };

extern "C" void func_003F8980(u8 *self, u8 *object, int kind) throw();
extern "C" void func_003F8AB0(u8 *self, u8 *object, u32 time);
extern "C" int func_003F91F0(u8 *object, float *out);
extern "C" int DynamicsConductor__GetNumberOfPylonsToBeTouched(u8 *self);
extern "C" int DynamicsConductor__GetNumberOfPylonsTouched(u8 *self);
extern "C" void func_00359C10(u8 *object, int i, int value, int enabled);
extern "C" int func_003FA228(u8 *self);
extern "C" void func_003FA238(u8 *self);
extern "C" void func_003FA248(u8 *self);
extern "C" int func_003FA2B0(u8 *self);

/* old g++ vtable entry of the course object (vptr at 0x10140) */
static inline VE *ventry(u8 *self, int off)
{
    return (VE *)(*(u8 **)(self + 0x10140) + off);
}

/* event clock (ticks) to frames since the start of the run */
static inline u32 elapsed(u32 now, int start)
{
    return now / 3 - start;
}

extern "C" void func_003F8D70(u8 *self, u8 *object)
{
    float penalty[4];
    u8 *state = object + 0x104;
    if (state[0x4B2]) return;
    u8 flags = state[0x4B3];
    if (flags & 2) { func_003F8980(self, object, 3); return; }
    if (flags & 4) { func_003F8980(self, object, 5); return; }
    if (flags & 1) { func_003F8980(self, object, 4); return; }
    switch (self[0xF81A]) {
    case 1:
        if (func_003F91F0(object, penalty)) {
            VE *e = ventry(self, 0x30);
            int (*submit)(...) = e->fn;
            int extra = (int)(penalty[0] * 50.0f);
            int start = I(state, 0x614);
            u32 now = (u32)(I(self, 0xF898) + extra) / 3;
            u8 *course = self + e->delta;
            u32 time = now - start;
            do { } while (0);
            if (submit(course, now, extra, 3) && I(*(u8 **)self, 0xE0)) {
                VE *e2 = ventry(self, 0x48);
                func_00359C10(object, e2->fn(self + e2->delta, object, 1), time, I(*(u8 **)self, 0xE4));
            }
            func_003F8AB0(self, object, time);
            return;
        }
        break;
    case 6:
        if (S(object, 0x5B3) == 1) func_003F8980(self, object, 6);
        break;
    }
    int n = DynamicsConductor__GetNumberOfPylonsToBeTouched(self);
    if (n > 0 && DynamicsConductor__GetNumberOfPylonsTouched(self) == n)
        func_003F8AB0(self, object, elapsed(I(self, 0xF898) + 50, I(state, 0x614)));
    if (func_003FA228(self) && !state[0x440]) {
        if (S(state, 0x4AF) == 1) func_003FA248(self);
        else func_003FA238(self);
        if (!func_003FA2B0(self))
            func_003F8AB0(self, object, elapsed(I(self, 0xF898) + 50, I(state, 0x614)));
    }
}
