/* compiler: ee-gcc2.96-nsa-nogcse */
/* Automatic gear-change step of the driver controller (inferred). Counts the shift hold timer
 * down, skips gear 4, damps the blend in gear 3 when both pedal pairs are set, then (when
 * allowed) asks the gearbox for the next gear up and down twice each and picks one by the
 * preference byte at 0x1F; a chosen gear restarts the 180-frame hold. Falls back to gear 6 when
 * no input byte is set. Field meanings are inferred from use. The gear byte is read into a u32
 * and compared as (u8): that keeps the original's lbu + andi pair. */
typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

struct State {
    char pad0[0x4A4];
    f32 rpm;
    char pad4a8[0x53C - 0x4A8];
    f32 speed;
};
struct Shift {
    char pad0[0x18];
    s16 timer;
    char pad1a[2];
    u8 gear;
    u8 b1D;
    char pad1e;
    u8 prefer;
    char pad20[0x2C - 0x20];
    f32 f2C;
    char pad30[4];
    f32 f34;
    char pad38[0x43 - 0x38];
    s8 b43;
    f32 f44;
    s8 b48, b49, b4A, b4B, b4C;
    char pad4d[0x6E - 0x4D];
    u8 b6E;
    char pad6f[0xE8 - 0x6F];
    char *car;
    void *box;
};

s32 func_0046BC80(void *box, s32 gear, s32 b, f32 rpm);
s32 func_0046BC98(void *box, s32 gear, s32 b, f32 rpm);
s32 func_00463C28(struct Shift *self, s32 gear, s32 flag);
s32 func_003F33D8(char *car);
void func_004684A8(char *car, s32 kind, f32 speed);

void func_00469AE8(struct Shift *self)
{
    char *car = self->car;
    void *box = self->box;
    struct State *st = (struct State *)(car + 0x104);
    s32 dir;
    f32 k;
    u32 gear;

    if (self->timer > 0) self->timer--;
    gear = self->gear;
    dir = 1;
    if ((u8)gear == 4) return;
    if ((u8)gear == 3) {
        if ((self->b4B && self->b49) || (self->b4C && self->b4A)) {
            if (st->speed < 8.333333f) self->timer++;
            else self->f34 *= 0.5f;
        }
        dir = 0;
    }
    switch (self->b43) {
    case 1: case 2: case 5:
        dir = 0;
        break;
    case 3: case 4:
        if ((u8)(gear - 1) < 2) dir = -1;
        break;
    }
    k = self->f44;
    if (self->timer > 0) k = 0.0f;
    if (0.0f < self->f2C) dir = 0;
    if (car[0x56A] == 1 && !self->b6E && dir == 1) dir = -1;
    if (dir > 0 && 0.0f < k) {
        s32 cur, up, t, dn, u, pick;
        cur = self->gear;
        up = func_0046BC80(box, cur, self->b1D, st->rpm);
        t = func_0046BC80(box, up, self->b1D, st->rpm);
        if (t >= 0) up = t;
        dn = func_0046BC98(box, cur, self->b1D, st->rpm);
        u = func_0046BC98(box, dn, self->b1D, st->rpm);
        if (u >= 0) dn = u;
        pick = -1;
        for (;;) {
            if (self->prefer == 1) {
                if (up >= 0) { pick = up; break; }
            } else if (self->prefer == 2 && dn >= 0) { pick = dn; break; }
            else if (up >= 0 && self->b43 != 3) { pick = up; break; }
            if (dn >= 0 && self->b43 != 4) pick = dn;
            break;
        }
        if (pick >= 0) {
            func_00463C28(self, pick, 0);
            self->timer = 180;
            if (func_003F33D8(self->car)) func_004684A8(self->car, 2, st->speed);
            k = 0.0f;
        }
    }
    self->f34 *= 1.0f - k;
    if (dir == 0) return;
    if (self->b48 + self->b49 + self->b4A + self->b4B + self->b4C != 0) return;
    if (self->gear == 6) return;
    func_00463C28(self, 6, 0);
}
