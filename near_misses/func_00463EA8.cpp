/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 531 instructions differ. Not part of the build. */
/* Gear selection / shift-ratio update: gear hysteresis on 0x1D, an engine torque product, a wheel load average, a one-step drag
 * integration, a distance check that sets states 0x43/0x1E, and the returned ratio. The only remaining difference is the
 * prologue: the original stores ret (1.0f, sp+0x10) right after the FPR saves, before the car loads; here it sinks into the
 * delay slot of the state==4 branch, which shifts the scheduling and register choice of the first few instructions. */
#include "types.h"

struct VEntry { short delta, index; int (*fn)(void *); };
struct Owner { char pad[0x10140]; char *vtable; };

struct Gear {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    f32 f4;
    f32 f8;
    char padC[0x12 - 0xC];
    s8 b12;
    char pad13[0x14 - 0x13];
    f32 f14;
    char pad18[0x1C - 0x18];
    f32 f1C;
    char pad20[0x28 - 0x20];
    u8 b28;
};

struct GearSet {
    int a;
    int n;
    int b;
    int c;
};

struct Info {
    f32 f0;
    char pad4[0x6C - 4];
    f32 f6C;
    f32 f70;
    f32 f74;
};

struct Car104 {
    f32 x;
    f32 z;
    char pad8[0x464 - 8];
    u16 m464;
    s8 m466;
    u8 m467;
    char pad468[0x4A4 - 0x468];
    f32 m4A4;
    char pad4A8[0x4B1 - 0x4A8];
    u8 m4B1;
    char pad4B2[0x4E8 - 0x4B2];
    f32 m4E8;
    f32 m4EC;
    char pad4F0[0x53C - 0x4F0];
    f32 m53C;
};

struct Wheel { char pad[0xEC]; };

struct Car {
    char pad0[0x10];
    char *eng;
    char pad14[0x104 - 0x14];
    Car104 c;
};

struct Engine {
    char pad0[1];
    u8 count;
    char pad2[0xC - 2];
    u8 bC;
    char padD[0x10 - 0xD];
    u8 b10;
    char pad11[0x3C - 0x11];
    s8 active[1];
};

struct Unk34C190 { char pad[0x58]; f32 f58; };

struct Self {
    char pad0[0x18];
    s16 m18;
    char pad1A[0x1C - 0x1A];
    u8 state;
    u8 gear;
    u8 m1E;
    u8 m1F;
    char pad20[0x24 - 0x20];
    f32 m24;
    f32 m28;
    char pad2C[0x43 - 0x2C];
    u8 m43;
    f32 m44;
    char pad48[0x51 - 0x48];
    s8 m51;
    char pad52[0x6A - 0x52];
    u8 m6A;
    char pad6B[0x70 - 0x6B];
    f32 m70;
    char pad74[0xBC - 0x74];
    f32 mBC;
    char padC0[0xE4 - 0xC0];
    Owner *owner;
    Car *car;
    void *mEC;
};

struct Tab { char pad[0xB]; u8 enable; char padC[0xDC - 0xC]; char a[0xC]; char b[0xC]; };
extern Tab D_00623E50;

extern "C" void func_00469F08(GearSet *, void *, int);
extern "C" f32 func_0046A0B0(void *);
extern "C" Gear *func_00469FC8(GearSet *, int);
extern "C" int func_003F33D8(Car *);
extern "C" void func_004684A8(Car *, f32, int);
extern "C" void func_004679C0(Self *);
extern "C" Info *func_00463BB8(Self *);
extern "C" f32 func_00359568(void *, f32);
extern "C" f32 func_00463988(Self *, f32, f32);
extern "C" Engine *func_00359510(char *);
extern "C" char *func_00360F80(char *, int, int);
extern "C" f32 func_00467470(Car *, int);
extern "C" f32 func_0057D2B8(f32);
extern "C" Unk34C190 *func_0034C190(Owner *, int);
extern "C" f32 func_00469490(Self *);

static inline f32 sqrtf_(f32 x)
{
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline f32 lerpN(f32 a, f32 b, f32 t, f32 n) { return a + (b - a) * t / n; }
static inline bool wheelOn(Engine *e, int i)
{
    if (i >= e->count) return false;
    return e->active[i] > 0;
}

struct EngTab { char pad[0x2D0]; f32 a[(0xFF0 - 0x2D0) / 4]; f32 b[8]; };

struct GearTab { char pad[8]; f32 ratio[1]; };

#define F(p, o) (*(f32 *)((char *)(p) + (o)))

extern "C" f32 func_00463EA8(Self *self)
{
    GearSet g;
    f32 ret;
    Info *info;
    Car104 *c;
    char *eng;
    void *ec;
    int n;
    int changed;
    f32 top;
    int idx;
    int ok;
    f32 lim;
    f32 load;
    f32 force;
    f32 drag;
    int step;
    int steps;
    f32 lo, hi, from;

    ret = 1.0f;
    c = &self->car->c;
    eng = self->car->eng;
    self->m43 = 0;
    if (self->state == 4) goto out;
    ec = self->mEC;
    func_00469F08(&g, ec, self->state);
    changed = 0;
    n = g.n;
    top = func_0046A0B0(ec);
    if (self->gear == 0 && top * 0.5f < c->m4A4) {
        self->gear = n;
        changed = 1;
    } else if (self->gear < n && func_00469FC8(&g, self->gear)->f14 <= c->m4A4) {
        self->gear++;
        changed = 1;
    } else if (self->gear == n && c->m4A4 < top * 0.5f) {
        self->gear = 0;
        changed = 0;
    } else if (self->gear != 0 && c->m4A4 < func_00469FC8(&g, self->gear - 1)->f14) {
        changed = 1;
        self->gear--;
    }
    if (changed) {
        if (func_003F33D8(self->car)) {
            if ((u8)(self->m1E - 1) < 2) {
                if (self->m24 - 0x1.0aaaa8p+3f < c->m53C) func_004684A8(self->car, self->m24, 0);
            }
        }
        func_004679C0(self);
    }
    info = func_00463BB8(self);
    idx = self->gear;
    ok = self->m1F;
    lim = self->m28;
    if (idx == n) idx = 0;
    if (func_00469FC8(&g, idx)->b2 == -0x80) {
        idx++;
        if (idx >= n) idx -= n;
    }
    if ((u8)(self->m1E - 3) < 2) {
        self->m43 = 2;
    } else if (ok != 0 && lim < c->m53C) {
        f32 r = info->f0;
        f32 k = self->mBC;
        Tab *t;
        int mode;
        mode = (u8)c->m466;
        if (c->m466 == 0) k = 1.0f;
        t = &D_00623E50;
        if (t->enable && mode - 1U < 2 && !c->m467) {
            f32 a = func_00359568(t->a, k);
            k += func_00463988(self, a, func_00359568(t->b, k));
        }
        r *= k;
        if ((*(u32 *)&c->m464 & 0xFFFF0000) == 0x10000) r *= self->m70;
        {
            Engine *e = func_00359510(eng);
            EngTab *arr = (EngTab *)(eng + 4);
            int bc = e->bC;
            int sel = e->b10;
            char *gr;
            int gi = func_00469FC8(&g, idx)->b12;
            f32 m;
            gr = func_00360F80(eng, bc, gi);
            m = ((GearTab *)gr)->ratio[gi];
            m *= func_00467470(self->car, gi);
            m *= func_00359568(gr + 0x1AC, F(eng, 0x103C) * 0.5f / arr->a[sel]);
            m *= F(gr, 0x16C);
            load = m * arr->b[sel];
            if (!(c->m4B1 & 0x10)) {
                int i;
                int cnt = 0;
                f32 sum = 0.0f;
                for (i = 0; i < e->count; i++) {
                    if (wheelOn(e, i)) {
                        cnt++;
                        int off = i * 0xEC;
                        sum += F((char *)self->car + off, 0x1B4);
                    }
                }
                if (cnt != 0) load = load * sum / (f32)cnt;
            }
        }
        steps = 1;
        from = c->m53C;
        force = 0.0f;
        hi = from;
        for (step = 1; step <= steps; step++) {
            f32 a, b, z, d, q;
            lo = hi;
            if (step == steps) hi = lim;
            else hi = from + (lim - from) * (f32)step / (f32)steps;
            z = info->f74;
            a = info->f70 * lo * lo + 1.0f;
            b = info->f70 * hi * hi + 1.0f;
            {
                Gear *gp = func_00469FC8(&g, idx);
                q = load * 0x1.399998p+3f;
                if (gp->b28 == 1) z = 0.0f;
            }
            a += z;
            d = F(eng, 0x101C);
            b += z;
            {
                f32 h = q * (a + b) * 0.5f;
                f32 inv = 1.0f / (h + h);
                if (d < inv) d = inv;
            }
            d *= 1.0f - func_0057D2B8(func_00469FC8(&g, idx)->f1C);
            force += (lo + hi) * (lo - hi) * d;
        }
        if (!((u8)c->m466 - 1U < 2) && !c->m467) force += c->m53C;
        {
            f32 s = (f32)func_00469FC8(&g, idx)->b1;
            s = s * 0x1.47ae14p-7f + 1.0f;
            if (s < 0x1.999998p-4f) s = 0x1.999998p-4f;
            force *= s;
        }
        if (1.0f < r) force /= r;
        {
            Owner *o = self->owner;
            VEntry *v = (VEntry *)(o->vtable + 0x30);
            if (v->fn((char *)o + v->delta) == 0 && (u8)c->m466 - 1U < 2) {
                force += (f32)self->m6A;
                if (self->m18 == 0 && 0.0f < self->m44) {
                    force += 10.0f;
                    if (self->m51 != -1 && 0.0f < func_0034C190(self->owner, self->m51)->f58) force += 8.0f;
                }
            }
        }
        {
            f32 dx = func_00469FC8(&g, idx)->f4 - c->x;
            f32 dz = func_00469FC8(&g, idx)->f8 - c->z;
            f32 dist = sqrtf_(dx * dx + dz * dz);
            if (force < dist) {
                f32 slack = 0.0f;
                f32 rem;
                if (r < 1.0f) slack = force * (1.0f / r - 1.0f);
                rem = dist - force;
                if (rem < slack + func_00469490(self)) self->m43 = 1;
                if (0.0f < slack && rem < slack) ret = rem / slack;
            } else {
                if (self->m1E == 0) self->m1E = 3;
                else self->m1E = 4;
                self->m43 = 2;
                if (func_003F33D8(self->car)) func_004684A8(self->car, c->m53C, 1);
            }
        }
    }
    if (self->state != 3) {
        f32 f = info->f6C;
        if (f < 1.0f) {
            f32 a = c->m4E8;
            f32 b = c->m4EC;
            f32 s = a + b;
            if (s != 0.0f) f = (f * a + b) / s;
        }
        ret *= f;
    }
out:
    return ret;
}
