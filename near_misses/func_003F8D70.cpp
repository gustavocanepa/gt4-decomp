/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 113 of 169 instructions differ. Not part of the build.
 * D330: the pylon start time is read into `start` before the virtual call (as the function's two
 * later blocks do, and as retail does: its lw 0x614 precedes the jalr) and subtracted at each use:
 * 117 -> 113. Reading it after the call scores 49 but moves a memory read across the call
 * (behaviour change), so it is not used.
 * Natural order (D189 ruling): mode = self[0xF81A] is read after the flags & 1 early return, as in
 * retail (its lbu -0x7E6 follows that return). The oracle certifies this text as the original up to
 * register allocation (D188: 5 pseudos, all on the time line): retail computes time straight into $a1
 * and the vtable entry into $v1; ours swaps them and adds a daddu $a1, $v1 copy, which shifts the
 * rows by two. The earlier 74/169 variant (D179) read mode before the early return only to realign
 * the rows; it was a layout workaround against retail's order and is not used. */
typedef unsigned char u8;
typedef unsigned int u32;
#define I(p,o) (*(int *)((u8 *)(p)+(o)))
#define S(p,o) (*(signed char *)((u8 *)(p)+(o)))
struct VE1 { short delta; short pad; int (*fn)(void *, int); };
struct VE2 { short delta; short pad; int (*fn)(void *, u8 *, int); };
extern "C" void func_00359C10(u8 *object, int i, int value, int enabled);
extern "C" u8 DynamicsConductor__GetNumberOfPylonsToBeTouched(u8 *self);
extern "C" short DynamicsConductor__GetNumberOfPylonsTouched(u8 *self);
extern "C" void func_003F8980(u8 *self, u8 *object, int kind) throw();
extern "C" void func_003F8AB0(u8 *self, u8 *object, u32 time);
extern "C" int func_003F91F0(u8 *object, float *out);
extern "C" int func_003FA228(u8 *self);
extern "C" void func_003FA238(u8 *self);
extern "C" void func_003FA248(u8 *self);
extern "C" int func_003FA2B0(u8 *self);

static inline u8 *vtable(u8 *self) { return *(u8 **)(self + 0x10140); }

/* Per-frame licence judge: a run already finished is ignored; flags in the car state end the
   run (course out, wrong way, ...); the time-attack modes finish on the goal line or once all
   pylons are touched, and the qualifying run is judged at the end of its lap. */
extern "C" void func_003F8D70(u8 *self, u8 *object) {
    u8 *state = object + 0x104;
    if (state[0x4B2]) return;
    u8 flags = state[0x4B3];
    if (flags & 2) { func_003F8980(self, object, 3); return; }
    if (flags & 4) { func_003F8980(self, object, 5); return; }
    if (flags & 1) { func_003F8980(self, object, 4); return; }
    u8 mode = self[0xF81A];
    switch (mode) {
    case 1: {
            float t;
            if (func_003F91F0(object, &t)) {
                u32 time = (u32)(I(self, 0xF898) + (int)(t * 50.0f)) / 3u;
                int start = I(state, 0x614);
                VE1 *e = (VE1 *)(vtable(self) + 0x30);
                if (e->fn(self + e->delta, time)) {
                    u8 *owner = *(u8 **)self;
                    if (I(owner, 0xE0)) {
                        VE2 *e2 = (VE2 *)(vtable(self) + 0x48);
                        int index = e2->fn(self + e2->delta, object, 1);
                        func_00359C10(object, index, time - start, I(*(u8 **)self, 0xE4));
                    }
                }
                func_003F8AB0(self, object, time - start);
                return;
            }
        break;
    }
    case 6:
        if (S(object, 0x5B3) == 1) func_003F8980(self, object, 6);
        break;
    }
    int n = DynamicsConductor__GetNumberOfPylonsToBeTouched(self);
    if (n > 0 && DynamicsConductor__GetNumberOfPylonsTouched(self) == n) {
        int start = I(state, 0x614);
        func_003F8AB0(self, object, (u32)(I(self, 0xF898) + 50) / 3u - start);
    }
    if (func_003FA228(self) == 0) return;
    if (state[0x440]) return;
    if (S(state, 0x4AF) == 1) func_003FA248(self);
    else func_003FA238(self);
    if (func_003FA2B0(self) != 0) return;
    int start = I(state, 0x614);
    func_003F8AB0(self, object, (u32)(I(self, 0xF898) + 50) / 3u - start);
}
