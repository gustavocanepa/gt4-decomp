/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_0036B0C8 (inferred): steps the car body's pitch and roll dynamics.
 * Sums the per-wheel suspension forces (0x420) and tire loads into the slot accumulators,
 * integrates the pitch rate (0x580 -> 0x568) and the roll rate (0x584 -> 0x56C) with clamps,
 * adds the steering-geometry and anti-roll terms for tag-1 layouts, rebuilds the body basis
 * (func_0036C9F8), then applies the vertical force: a plain load/gravity sum in mode 0,
 * otherwise contact normals scaled by each wheel's compression, minus the downforce near
 * the ground for config type 7.
 */
typedef int s32; typedef float f32; typedef unsigned char u8; typedef signed char s8;

#define F(p, off) (*(f32 *)((char *)(p) + (off)))

struct Row { u8 slot[8]; u8 side[8]; };
struct Rec { u8 tag, count; char pad2[2]; Row row[4]; };
struct Wheel { f32 f00; char pad4[0x1C]; f32 f20; char pad24[0x24]; f32 f48; char pad4C[0x54]; f32 fA0; char padA4[0xEC - 0xA4]; };

extern "C" Rec *func_00359510(char *);
extern "C" void func_0036AF30(char *, f32 *, f32 *);
extern "C" s32 func_0036AE20(char *);
extern "C" void func_0036C9F8(f32 *, f32 *, f32 *, f32, f32, f32);
extern "C" f32 func_0057D118(f32, f32);
extern "C" f32 func_0057D1F0(f32);
extern "C" f32 func_0057D2B8(f32);
extern "C" f32 func_0057D380(f32);
extern f32 D_0062076C, D_00620770, D_00620774, D_00620778, D_0062077C, D_00620780;
extern u8 D_00620DEC;

static inline u8 slotOf(Rec *rec, s32 i) { u8 a = 0; if (i < rec->count) a = rec->row[1].slot[i]; return a; }
static inline f32 at330(char *cfg, s32 slot) { char *p = cfg + 0x14; return F(p, 0x330 + slot * 0x58); }
static inline f32 &field(char *p, s32 off) { return *(f32 *)(p + off); }
static inline f32 &velOf(char *body, s32 k) { return field(body, 0x540 + k * 4); }
static inline f32 upOf(char *body, s32 k) { return field(body, 0x20 + k * 4); }
static inline Wheel *wheel(char *self, s32 i) { return (Wheel *)(self + 0x164) + i; }
static inline f32 load(Wheel *w) { f32 v = w->fA0; if (w->f48 == 0.0f) v = 0.0f; return v; }

extern "C" void func_0036B0C8(char *self) {
    f32 out[2];
    f32 acc[3];
    f32 tmp[3];
    char *st = self + 0x104;
    char *cfg = *(char **)(self + 0x10);
    Rec *rec = func_00359510(cfg);
    f32 rate = F(self, 0x54C);
    func_0036AF30(self, &out[0], &out[1]);
    if (func_0036AE20(self))
        return;
    s32 i, j, k;
    char *table;
    acc[0] = acc[1] = 0.0f;
    for (j = 0; j < rec->count; j++)
    {
        f32 v = F(st, 0x420 + j * 4);
        acc[rec->row[1].slot[j]] += v;
    }
    for (j = 0; j < rec->count; j++) {
        f32 v = load(wheel(self, j));
        acc[rec->row[1].slot[j]] += v;
    }
    f32 vel = F(st, 0x580) + (acc[0] * F(cfg, 0x11C) - acc[1] * F(cfg, 0x120) + out[0]) * rate;
    f32 lim = 0x1.921fb4p+0f;
    if (vel > lim) vel = lim;
    else if (vel < -lim) vel = -lim;
    F(st, 0x568) += vel * rate;
    if (F(st, 0x568) < -0x1.921fb2p-1f) { F(st, 0x568) = -0x1.921fb2p-1f; vel = 0.0f; }
    else if (F(st, 0x568) > 0x1.921fb2p-1f) { F(st, 0x568) = 0x1.921fb2p-1f; vel = 0.0f; }
    F(st, 0x580) = vel;

    acc[0] = acc[1] = 0.0f;
    for (i = 0; i < rec->count; i++) {
        u8 slot = rec->row[1].slot[i];
        u8 side = rec->row[1].side[i];
        f32 v = F(st, 0x420 + i * 4);
        if (side == 0) acc[slot] += v;
        else {
            bool neg = side == 1;
            if (neg) acc[slot] -= v;
        }
    }
    {
        for (i = 0; i < rec->count; i++) {
            f32 v = load(wheel(self, i));
            u8 slot = rec->row[1].slot[i];
            u8 side = rec->row[1].side[i];
            if (side == 0) acc[slot] += v;
            else {
                bool neg = side == 1;
                if (neg) acc[slot] -= v;
            }
        }
    }
    if (rec->tag == 1) {
        f32 g = D_00620770;
        f32 force = -F(st, 0x65C) * D_0062076C;
        if (0.0f < g) {
            table = (char *)(slotOf(rec, i) * 4 + (s32)cfg);
            f32 half = F(table, 0x2D4) * 0.5f;
            f32 steer = F(st, 0x56C);
            f32 c = func_0057D380(steer);
            f32 angle = func_0057D118(g * func_0057D2B8(steer) - half * c, g * func_0057D1F0(steer));
            f32 ratio = g * func_0057D1F0(steer);
            ratio /= func_0057D1F0(angle);
            f32 weight = F(st, 0x4D4) * 0x1.399998p+3f;
            force += weight * func_0057D2B8(angle) * ratio;
        }
        force -= F(st, 0x5B8) * D_00620774;
        i = 0;
        if (i < rec->count) {
            table = cfg + 4;
            for (; i < rec->count; i++) {
                f32 radius = F(table, 0x2C0 + slotOf(rec, i) * 4);
                tmp[i] = wheel(self, i)->f20 / radius;
                tmp[i] *= func_0057D1F0(wheel(self, i)->f00);
            }
        }
        force += D_00620778 * tmp[0] * F(st, 0x480);
        force += D_0062077C * tmp[0] * F(st, 0x57C);
        force += D_00620780 * tmp[1] * F(st, 0x57C);
        acc[0] += force;
        acc[1] += force;
    }
    vel = F(st, 0x584) + (acc[0] * F(cfg, 0x124) + acc[1] * F(cfg, 0x128)) * rate;
    lim = 0x1.921fb4p+3f;
    if (vel > lim) vel = lim;
    else if (vel < -lim) vel = -lim;
    F(st, 0x56C) += vel * rate;
    lim = 0x1.921fb2p-1f;
    if (F(st, 0x56C) < -lim) { F(st, 0x56C) = -lim; vel = 0.0f; }
    else if (F(st, 0x56C) > lim) { F(st, 0x56C) = lim; vel = 0.0f; }
    F(st, 0x584) = vel;
    f32 *up = &F(st, 0x24);
    func_0036C9F8(&F(st, 0xC), &F(st, 0x18), up, F(st, 0x568), F(st, 0x56C), F(st, 0x570));

    s32 mode = D_00620DEC;
    if (!mode) mode = rec->tag == 1;
    if (!mode) {
        f32 sum = 0.0f;
        for (j = 0; j < rec->count; j++)
            sum += F(st, 0x420 + j * 4);
        for (j = 0; j < rec->count; j++)
            sum += load(wheel(self, j));
        sum += out[1];
        sum /= F(st, 0x4D8);
        F(st, 0x558) = sum - F(st, 0x2C) * 0x1.399998p+3f;
        sum *= rate;
        for (j = 0; j < 3; j++)
            velOf(st + 4, j) += upOf(st + 4, j) * sum;
        F(st, 0x54C) -= rate * 0x1.399998p+3f;
        return;
    }
    for (k = 0; k < 3; k++)
        acc[k] = 0.0f;
    for (j = 0; j < rec->count; j++) {
        Wheel *w = wheel(self, j);
        f32 *n;
        if (mode == 2) {
            char *p = self + 0x7B8 + j * 0x34;
            tmp[0] = F(p, 0x1C);
            tmp[2] = F(p, 0x20);
            tmp[1] = -F(p, 0x24);
            n = tmp;
        } else {
            n = &F(st, 0x54);
        }
        f32 dot = 0.0f;
        for (k = 0; k < 3; k++)
            dot += n[k] * up[k];
        f32 d = w->f48;
        d -= at330(cfg, slotOf(rec, j));
        if (d < 0.0f) d = 0.0f;
        dot *= d;
        for (k = 0; k < 3; k++)
            acc[k] += dot * n[k];
    }
    f32 lift = out[1];
    lift -= F(st, 0x5A8) + F(st, 0x5AC);
    if (*(u8 *)(cfg + 0x1077) == 7) {
        f32 h = F(st, 0x8) - F(st, 0x38);
        h -= F(cfg, 0x3C) + 0x1.999998p-4f;
        f32 down = F(cfg, 0x1084);
        if (h <= 0.0f) lift -= down;
        else if (!(0x1.999998p-4f < h)) lift -= down * (1.0f - h * 10.0f);
    }
    for (k = 0; k < 3; k++)
        acc[k] += lift * upOf(st + 4, k);
    for (k = 0; k < 3; k++)
        acc[k] /= F(st, 0x4D8);
    acc[2] -= 0x1.399998p+3f;
    f32 vert = 0.0f;
    for (k = 0; k < 3; k++) {
        velOf(st + 4, k) += acc[k] * rate;
        vert += acc[k] * upOf(st + 4, k);
    }
    F(st, 0x558) = vert;
}
