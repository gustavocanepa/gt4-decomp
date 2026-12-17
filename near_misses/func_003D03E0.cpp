/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (redundant if (n > 0) guards; w reused for unrelated values; duplicate xfr/xfv templates; single-use pointers; strength-reduction pointer beside elem()). Rewritten naturally it is 397 of 447 instructions off. Not part of the build. */
/*
 * func_003D03E0 (race unit 0x3CCAE0, inferred): per-frame update of the cars' pit crew/box
 * positions: steps each crew member, moves it through the box's two affine transforms (world to
 * box-local at 0x78DC and back at 0x7924), and undoes the move when the box test fails.
 *
 * Shape notes, each fixing part of the original's schedule or allocation:
 * - The box head halves the first call's result in the same expression (`-call * 0.5f`), so the
 *   inner loop's setup is scheduled between the first two calls, as in the original.
 * - The move-and-transform block is an inline V2::step() method on p: x goes through `this`, a
 *   copy alias analysis cannot see through, while y folds to its stack slot.
 * - unit and m are pointers stepped by the loops; a byte offset k = i * 4 is shared by the state
 *   read and the pos offset, and elem() splits u's address, so loop strength reduction orders the
 *   outer givs, stack slots and add operands as the original does.
 * - w is one function-scope temporary (the first loop's -s, and the undo block's y), which puts
 *   the undo's y value in $f2.
 * - The two `if (n > 0)` guards are not redundant for the code: without them the loops' pointer
 *   setup moves above the loop test.
 */
typedef int s32; typedef unsigned int u32; typedef float f32;

struct Pitmen;
extern "C" s32 Pitmen__isValid(Pitmen *);
extern "C" s32 func_0034C750(char *);
extern "C" void *func_0034C190(char *, s32);
extern "C" f32 func_003448B8(void *, f32);
extern "C" f32 func_00344798(void *, f32);
extern "C" f32 func_00344828(void *, f32);
extern "C" f32 func_003447F8(void *, f32);
extern "C" void func_0057D8A0(f32, f32 *, f32 *);
extern "C" s32 func_003C9F38(void *);
extern "C" void func_003D3040(Pitmen *, s32);
extern "C" void func_003CD430(Pitmen *, s32, char *);
extern "C" void func_003D0D88(Pitmen *, s32, char *);
extern "C" void Pitmen__update(Pitmen *, s32, char *, f32);
extern "C" void RaceSoundPlay(void *, s32, s32, f32, f32);
extern "C" void RaceSoundStop(void *, s32);
extern "C" void func_003CF570(Pitmen *, char *, f32);
extern "C" f32 func_003F3708(void *);
extern "C" f32 func_003F3720(void *);
extern "C" f32 func_003F3738(void *);
extern "C" s32 Pitmen__is_tireman(s32);
extern "C" s32 func_003D34D8(void *, void *);
extern "C" void func_003CAFE0(void *);

struct Box;
struct Sphere;
struct V2 {
    f32 x, y;
    void step(char *m, Box &box, Sphere &sp, V2 &d, f32 k, f32 c, f32 s, f32 rad);
};
struct Box { f32 v[8]; Box() __asm__("func_003D34A8"); f32 &cx() { return v[4]; } f32 &cy() { return v[5]; } };
struct Sphere { f32 r, x, y, w; Sphere() __asm__("func_003D3490"); void set(f32 a, f32 b) { x = a; y = b; } };
struct Pair { s32 a, b; };
struct V3 { f32 x, y, z; };
struct Rows { char pad[0x98B0]; Pair pair[6]; };
static inline s32 crewCount() { return 6; }
struct Pos2 { char pad[0x90F0]; f32 v[6][3]; };
static inline void set(V2 *v, f32 x, f32 y) { v->x = x; v->y = y; }
#define F(p, o) (*(f32 *)((char *)(p) + (o)))
#define I(p, o) (*(s32 *)((char *)(p) + (o)))
template <int O> static inline void xfr(char *m, const f32 &x, const f32 &y, f32 &ox, f32 &oy) {
    ox = F(m, O) * x + F(m, O + 4) * y + F(m, O + 8);
    oy = F(m, O + 12) * x + F(m, O + 16) * y + F(m, O + 20);
}
template <int O> static inline void xfv(char *m, const f32 &x, f32 y, f32 &ox, f32 &oy) {
    ox = F(m, O) * x + F(m, O + 4) * y + F(m, O + 8);
    oy = F(m, O + 12) * x + F(m, O + 16) * y + F(m, O + 20);
}
static inline void add(f32 &v, f32 dv) { v += dv; }
inline void V2::step(char *m, Box &box, Sphere &sp, V2 &d, f32 k, f32 c, f32 s, f32 rad) {
    d.x = k * -c;
    d.y = k * -s;
    add(x, d.x);
    add(y, d.y);
    sp.r = rad;
    xfv<0x78DC>(m, x, y, box.v[4], box.v[5]);
    xfr<0x7924>(m, box.cx(), box.cy(), x, y);
    sp.set(x, y);
}

static inline char *elem(char *base, s32 j) { return base + j * 0x178; }
static inline f32 at(char *base, s32 off) { return *(f32 *)(base + off); }
extern "C" void func_003D03E0(Pitmen *self, char *owner, f32 dt) {
    f32 s, c, w;
    s32 i;
    if (!Pitmen__isValid(self)) return;
    bool ok = func_0034C750(owner);
    if (!ok) return;
    s32 n = I(owner, 0xF8A0);
    I(self, 0x9670) ^= 1;
    I(self, 0x96D0) += 1;
    for (i = 0; i < n; i++) {
        char *m = (char *)self + i * 0xA0;
        void *car = func_0034C190(owner, i);
        func_0057D8A0(func_003448B8(car, 0.0f), &s, &c);
        F(m, 0x790C) = c;
        F(m, 0x7910) = s;
        w = -s;
        F(m, 0x7918) = w;
        F(m, 0x791C) = c;
        f32 x = func_00344798(car, 0.0f);
        f32 y = func_00344828(car, 0.0f);
        F(m, 0x7914) = x;
        F(m, 0x7920) = y;
        F(m, 0x7924) = F(m, 0x790C);
        F(m, 0x7928) = F(m, 0x7918);
        F(m, 0x792C) = -F(m, 0x790C) * x - F(m, 0x7918) * y;
        F(m, 0x7930) = F(m, 0x7910);
        F(m, 0x7934) = F(m, 0x791C);
        F(m, 0x7938) = -F(m, 0x7910) * x - F(m, 0x791C) * y;
    }
    i = 0;
    if (n > 0) {
    s32 *flag = &I(self, 0x9290);
    s32 *cur = &I(self, 0x9684);
    s32 *prev = &I(self, 0x969C);
    for (; i < n; i++) {
        void *car = func_0034C190(owner, i);
        prev[i] = cur[i];
        cur[i] = func_003C9F38(car);
        if (cur[i] != prev[i]) {
            func_003D3040(self, i);
            if (cur[i] != prev[i] + 1 && cur[i] != 0) {
                func_003CD430(self, i, owner);
            }
        }
        if (cur[i] == 1) {
            flag[i] = 1;
        } else if (cur[i] == 0) {
            flag[i] = 0;
        }
    }
    }
    for (i = 0; i < crewCount(); i++) {
        if ((i & 1) == I(self, 0x9670)) {
            I(self, 0x4364 + i * 0xAA4) = 1;
        }
    }
    for (i = 0; i < n; i++) {
        func_003D0D88(self, i, owner);
        Pitmen__update(self, i, owner, dt);
    }
    s32 all = 1;
    for (i = 0; i < n; i++) {
        if (((Rows *)((char *)self + 8))->pair[i].a != 0) {
            all = 0;
            break;
        }
    }
    if (all) RaceSoundStop((char *)self + 0x98E8, 1);
    for (i = 0; i < n; i++) {
        if (((Rows *)((char *)self + 8))->pair[i].a == ((Rows *)((char *)self + 8))->pair[i].b) continue;
        if (((Rows *)((char *)self + 8))->pair[i].a == 0) continue;
        RaceSoundPlay((char *)self + 0x98E8, 0x46, 0x40, 1.0f, 1.0f);
        break;
    }
    func_003CF570(self, owner, dt);
    I(self, 0x9678) = -1;
    Box box;
    i = 0;
    if (n > 0) {
    char *m = (char *)self;
    for (; i < n; m += 0xA0, i++) {
        s32 k = i * 4;
        s32 st = I(self, 0xB4 + k);
        void *car = func_0034C190(owner, i);
        if (st != 8) continue;
        s32 off = 0x90F4 + k * 3;
        if (__builtin_fabsf(func_003447F8(car, 0.0f) - at((char *)self + 8, off)) > 2.0f) continue;
        f32 l = -func_003F3738(car) * 0.5f;
        f32 b = -func_003F3708(car);
        f32 r = func_003F3738(car) * 0.5f;
        f32 t = func_003F3720(car);
        box.v[0] = l;
        box.v[1] = b;
        box.v[2] = r;
        box.v[3] = t;
        V2 p, d;
        f32 *tx = &box.v[4];
        f32 *ty = &box.v[5];
        f32 *px = &p.x;
        f32 *py = &p.y;
        s32 j = 0;
        char *unit = (char *)self + i * 0x8D0 + 0x3E4;
        for (; j < 5; unit += 0x178, j++) {
            char *u = elem((char *)self, j) + i * 0x8D0;
            set(&d, 0.0f, 0.0f);
            *px = F(u, 0x3E8);
            *py = F(u, 0x3F0);
            Sphere sp;
            func_0057D8A0(F(u, 0x3F4), &c, &s);
            f32 rad, k;
            if (Pitmen__is_tireman(j)) {
                rad = 0x1.999998p-3f;
                k = 0x1.333332p+0f;
            } else {
                rad = 0.25f;
                k = 0x1.8a3d70p-1f;
            }
            p.step(m, box, sp, d, k, c, s, rad);

            if (func_003D34D8(&box, &sp)) {
                xfr<0x790C>(m, sp.x, sp.y, *tx, *ty);
                xfr<0x78F4>(m, *tx, *ty, *px, *py);
                *px -= d.x;
                w = *py;
                w -= d.y;
                *py = w;
                F(u, 0x3E8) = *px;
                F(u, 0x3F0) = *py;
                func_003CAFE0(unit);
            }
        }
    }
    }
}
