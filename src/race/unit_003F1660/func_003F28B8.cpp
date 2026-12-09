/* compiler: ee-gcc2.96-nsa-nogcse */
/* Per-mode target weights for the two smoothed outputs at state+0x594/0x598 (state = self+0x104, mode = owner byte +0x1077).
 * Modes 1/4/5/6 run hysteresis latches on the flag bytes +0x592/+0x593 (thresholds at owner +0x1078/+0x107C, value +0x53C,
 * aux +0x48C; mode 4 adds a lateral latch on +0x554 / 9.8), mode 2 uses the curve func_003F2798. Each output then moves
 * toward its target at owner rate +0x1080 (doubled for the second output) times the step at self+0x54C, without overshoot. */
#include "types.h"

extern "C" void *func_005A48D8(void *, s32, u32);
struct func_003F2798_p;
extern "C" f32 func_003F2798(struct func_003F2798_p *p, f32 x);

#define F(p, o) (*(f32 *)((char *)(p) + (o)))
#define B(p, o) (*(u8 *)((char *)(p) + (o)))

extern "C" void func_003F28B8(char *self) {
    char *owner = *(char **)(self + 0x10);
    s32 mode = B(owner, 0x1077);
    if (mode == 0) return;
    f32 target[2];
    func_005A48D8(target, 0, 8);
    char *state = self + 0x104;
    s32 n = 1;
    u32 s;
    switch (mode) {
    case 1: {
        f32 hi = F(owner, 0x107C);
        f32 lo = F(owner, 0x1078);
        s = B(state, 0x592);
        if (s == 0) {
            if (hi <= F(state, 0x53C)) { B(state, 0x592) = 1; s = 1; }
        } else if (F(state, 0x53C) < lo) { B(state, 0x592) = 0; s = 0; }
        if (s == 1) target[0] = 1.0f; else target[0] = 0.0f;
        break;
    }
    case 2:
        target[0] = func_003F2798((struct func_003F2798_p *)self, F(state, 0x53C));
        break;
    case 4: {
        n = 2;
        f32 hi = F(owner, 0x107C);
        f32 lo = F(owner, 0x1078);
        s = B(state, 0x592);
        if (s == 0) {
            if (hi <= F(state, 0x53C) && 0.5f <= F(state, 0x48C)) { B(state, 0x592) = 1; s = 1; }
        } else if (F(state, 0x53C) < lo || F(state, 0x48C) < 0x1.999998p-4f) { B(state, 0x592) = 0; s = 0; }
        if (s == 1) target[0] = 1.0f;
        s32 r = B(state, 0x593);
        f32 g = F(state, 0x554) / 0x1.399998p+3f;
        if ((u8)r == 0) {
            if (0.5f <= g) { B(state, 0x593) = 1; r = 1; }
            else if (g <= -0.5f) { B(state, 0x593) = 2; r = 2; }
        } else if ((u8)r == 1) {
            if (g < 0x1.999998p-3f) { B(state, 0x593) = 0; r = 0; }
        } else {
            if (-0x1.999998p-3f < g) { B(state, 0x593) = 0; r = 0; }
        }
        if ((u8)r == 1) target[1] = 1.0f;
        else if ((u8)r == 2) target[1] = -1.0f;
        break;
    }
    case 5: {
        f32 hi = F(owner, 0x107C);
        f32 lo = F(owner, 0x1078);
        s = B(state, 0x592);
        if (s == 0) {
            if (hi <= F(state, 0x53C) && 0.5f <= F(state, 0x48C)) { B(state, 0x592) = 1; s = 1; }
        } else if (F(state, 0x53C) < lo || F(state, 0x48C) < 0x1.999998p-4f) { B(state, 0x592) = 0; s = 0; }
        if (s == 1) target[0] = 1.0f;
        break;
    }
    case 6: {
        f32 hi = F(owner, 0x107C);
        f32 lo = F(owner, 0x1078);
        f32 v = 0x1.638e36p+1f;
        switch (B(state, 0x592)) {
        case 0: {
            f32 x = F(state, 0x53C);
            if (v <= x && 0.5f <= F(state, 0x48C)) B(state, 0x592) = 2;
            else if (hi <= x) B(state, 0x592) = 1;
            break;
        }
        case 1: {
            f32 x = F(state, 0x53C);
            if (v <= x && 0.5f <= F(state, 0x48C)) B(state, 0x592) = 2;
            else if (x < lo) B(state, 0x592) = 0;
            break;
        }
        case 2:
            if (F(state, 0x48C) < 0x1.999998p-4f) {
                if (lo <= F(state, 0x53C)) B(state, 0x592) = 1;
                else B(state, 0x592) = 0;
            } else if (F(state, 0x53C) < 0x1.1c71c6p-1f) B(state, 0x592) = 0;
            break;
        }
        s = B(state, 0x592);
        if (s == 2) target[0] = 1.0f;
        else if (s == 1) target[0] = 0x1.3B13B0p-3f;
        else target[0] = 0.0f;
        break;
    }
    }
    for (s32 i = 0; i < n; i++) {
        f32 rate = F(*(char **)(self + 0x10), 0x1080);
        f32 up = rate;
        if (i == 1) { rate += rate; up = rate; }
        f32 c = ((f32 *)(state + 0x594))[i];
        f32 t = target[i];
        if (c < t) {
            ((f32 *)(state + 0x594))[i] = c + up * F(self, 0x54C);
            if (t < ((f32 *)(state + 0x594))[i]) ((f32 *)(state + 0x594))[i] = t;
        } else if (t < c) {
            ((f32 *)(state + 0x594))[i] = c - rate * F(self, 0x54C);
            if (((f32 *)(state + 0x594))[i] < t) ((f32 *)(state + 0x594))[i] = t;
        }
    }
}
