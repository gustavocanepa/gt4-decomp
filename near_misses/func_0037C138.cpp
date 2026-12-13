/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (X()/Y()/Z() reference accessors to pin saved registers; redundant case 0 beside default). Rewritten naturally it is 506 of 515 instructions off. Not part of the build. */
/*
 * func_0037C138 (inferred): per-frame update of a path-driven camera in the CameraSys unit (sibling of
 * func_0037EA78). The path record (+0x198) gives the progress t (by frame counter, or by the car's course
 * distance), two curves of weights (+0x64) and look offsets (+0x50), the eye (+0x34), the target (+0x40,
 * or the car's position through the matrix at +0xDC when attached at +0x1A0), the field of view (+0x4C,
 * optionally from the target distance) and the roll curve (+0x6C). Filters at +0x450..+0x4E0 smooth the
 * weights, angles, field of view and range: initialised on the first frame (+0x184), stepped after. The
 * results go to the camera record and to the view matrix (func_004A79D8.. as in func_00382E30).
 *
 * Source forms that decide the code: every vector is reached through the reference accessors X()/Y()/Z(),
 * which keeps &ang.y, &ang.z, &s, &eye.y and &eye.z in s-registers (the rest rematerialised) and keeps the
 * first ang.X() store alive; the init calls sit in an if, the step calls follow it (gcse puts the filter
 * addresses in the else arm); the range factor is 1.0 unless the first random draw is below 0.16.
 */
#include "types.h"
#include "m2c_macros.h"

static inline float sqrt_(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" f32 func_0036EA50(void *) throw();
extern "C" f32 func_0036EA98(void *) throw();
extern "C" f32 func_0036EBE8(f32, f32, f32) throw();
extern "C" f32 func_0036EDB0(f32) throw();
extern "C" void func_00384E58(char *, char *, f32, f32, f32);
extern "C" void func_00384EE8(char *, char *, s32, f32, f32);
extern "C" void func_00385058(char *, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00385098(char *, f32);
extern "C" f32 RaceCourse__getCourseLength(void *);
extern "C" f32 func_003DDBC8(s32, f32);
extern "C" void func_003FC618(char *, f32 *);
extern "C" void func_003FC7B0(f32 *, char *, f32);
extern "C" void func_003FC860(f32 *, char *, f32);
extern "C" f32 func_003FC8E8(char *, f32, s32 *);
extern "C" f32 func_003FC9A0(char *, s32, s32 *);
extern "C" f32 func_003FD260(void *, char *);
extern "C" f32 func_003FD7E0(f32, f32, f32, f32);
extern "C" void func_004A0690();
extern "C" void func_004A06F0();
extern "C" void func_004A53F8();
extern "C" void func_004A5400();
extern "C" void func_004A7454();
extern "C" void func_004A7550(char *);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A79D8(f32);
extern "C" f32 func_00578598(char *);
extern "C" f32 func_0057D008(f32);
extern "C" f32 func_005F5010(f32 *);
extern "C" void func_005F5040(f32 *, f32 *);
extern "C" void func_005F5230(f32 *, char *);
extern "C" void func_005F5268(f32 *, f32 *);

struct V { f32 x, y, z; f32 &X() { return x; } f32 &Y() { return y; } f32 &Z() { return z; } };
static inline f32 current(char *filter) { return *(f32 *)filter; }

extern "C" s32 func_0037C138(char *self, char *owner, s32 unused, char *car) {
    V eye;
    V m;
    V d;
    V ang;
    V w;
    V s;
    s32 done;
    f32 roll = 0.0f;
    char *path = M2C_FIELD(self, char **, 0x198);
    s32 flags = 0;
    f32 base = M2C_FIELD(self, f32 *, 0x14C);
    f32 t;
    switch (M2C_FIELD(path, s32 *, 0) & 0x30) {
    case 0x10:
        t = func_003FC9A0(path, M2C_FIELD(self, s32 *, 0x140), &done);
        break;
    case 0:
    default:
        t = func_003FC8E8(path, func_003FD7E0(M2C_FIELD(path, f32 *, 4), M2C_FIELD(path, f32 *, 8),
                                              RaceCourse__getCourseLength(M2C_FIELD(self, void **, 0x190)), M2C_FIELD(car, f32 *, 0x34)),
                          &done);
        break;
    }
    if (M2C_FIELD(self, s32 *, 0x184) && 0.5f < t)
        M2C_FIELD(self, s32 *, 0x180) = 1;
    func_003FC860(&w.X(), path + 0x64, t);
    if (M2C_FIELD(self, s32 *, 0x180)) {
        w.X() = 1.0f;
        w.Y() = 1.0f;
        w.Z() = 1.0f;
    }
    func_003FC860(&s.X(), path + 0x50, t);
    if (M2C_FIELD(self, s32 *, 0x184)) {
        func_00385058(self + 0x450, w.X(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        func_00385058(self + 0x474, w.Y(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        func_00385058(self + 0x498, s.X(), 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
        func_00385058(self + 0x4BC, s.Y(), 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
    } else {
        func_00385098(self + 0x450, w.X());
        func_00385098(self + 0x474, w.Y());
        func_00385098(self + 0x498, s.X());
        func_00385098(self + 0x4BC, s.Y());
    }
    w.X() = current(self + 0x450);
    w.Y() = current(self + 0x474);
    s.X() = current(self + 0x498);
    s.Y() = current(self + 0x4BC);
    s32 attached = M2C_FIELD(self, s32 *, 0x1A0);
    if (M2C_FIELD(self, s32 *, 0x188) && (M2C_FIELD(path, s32 *, 0) & 0x200) && M2C_FIELD(self, s32 *, 0x180) == 0)
        attached = 0;
    if (!attached) {
        func_003FC7B0(&m.X(), path + 0x40, t);
        base = 1.0f;
    } else {
        roll = 0.3f;
        func_003FC618(car, &m.X());
        func_005F5230(&m.X(), self + 0xDC);
    }
    s32 follow = M2C_FIELD(self, s32 *, 0x1A0) != 0;
    func_003FC7B0(&eye.X(), path + 0x34, t);
    func_005F5040(&m.X(), &d.X());
    func_005F5268(&d.X(), &eye.X());
    f32 dist = sqrt_(func_005F5010(&d.X()));
    ang.X() = func_0036EA50(&d);
    ang.Y() = func_0036EA98(&d);
    ang.Z() = 0.0f;
    if (M2C_FIELD(path, s32 *, 0x6C))
        ang.Z() = func_003DDBC8(M2C_FIELD(path, s32 *, 0x6C), t);
    f32 lo = M2C_FIELD(path, f32 *, 0x5C);
    f32 hi = M2C_FIELD(path, f32 *, 0x60);
    f32 raw = func_003DDBC8(M2C_FIELD(path, s32 *, 0x4C), t);
    f32 fov;
    if (M2C_FIELD(path, s32 *, 0) & 0x100)
        fov = 2.0f * func_0057D008(1.0f / ((dist + dist) / raw)) / 0x1.1df468p-6f;
    else
        fov = raw;
    if (fov <= lo) fov = lo;
    if (hi <= fov) fov = hi;
    f32 zoom = fov / base;
    if (zoom < 1.0f) zoom = 1.0f;
    ang.Y() -= s.X() * zoom * 0.5f;
    ang.X() = func_0036EBE8(ang.X(), zoom, roll);
    ang.X() = ang.X() + s.Y() * zoom * 0.5f;
    if (M2C_FIELD(self, s32 *, 0x184)) {
        func_00384E58(self + 0x1B0, M2C_FIELD(self, char **, 0x1AC), ang.X(), ang.X(), w.X());
        func_00384E58(self + 0x2DC, M2C_FIELD(self, char **, 0x1AC), ang.Y(), ang.Y(), w.Y());
        func_00385058(self + 0x408, ang.Z(), 300.0f, -40.0f, 1.0f, 0.0f, 150.0f, 150.0f);
        func_00385058(self + 0x42C, fov, 100.0f, -20.0f, 1.0f, 0.0f, 150.0f, 100.0f);
        f32 range = 1.0f;
        if (func_00578598(M2C_FIELD(self, char **, 0x1AC)) < 0.16f) range = func_00578598(M2C_FIELD(self, char **, 0x1AC)) - 0.5f;
        func_00385058(self + 0x4E0, range, 50.0f, -20.0f, 1.0f, 2.0f, 25.0f, 25.0f);
    }
    func_00384EE8(self + 0x1B0, M2C_FIELD(self, char **, 0x1AC), w.X() <= 1.0f, ang.X(), w.X());
    func_00384EE8(self + 0x2DC, M2C_FIELD(self, char **, 0x1AC), w.Y() <= 1.0f, ang.Y(), w.Y());
    func_00385098(self + 0x408, ang.Z());
    func_00385098(self + 0x42C, fov);
    func_00385098(self + 0x4E0, 2.0f);
    if (follow) {
        ang.X() = current(self + 0x1B0);
        ang.Y() = current(self + 0x2DC);
        ang.Z() = current(self + 0x408);
    }
    fov = current(self + 0x42C);
    ang.Z() *= M2C_FIELD(self, f32 *, 0x1A4);
    func_004A0690();
    func_004A53F8();
    func_004A7454();
    func_004A79D8(ang.Z());
    func_004A7988(ang.X());
    func_004A79B0(ang.Y());
    func_004A7844(-eye.X(), -eye.Y(), -eye.Z());
    func_004A7550(self + 0x100);
    func_004A5400();
    func_004A06F0();
    if (M2C_FIELD(car, void **, 0x10))
        dist = func_003FD260(M2C_FIELD(car, void **, 0x10), self + 0x100) + 0.7f;
    f32 k = current(self + 0x4E0);
    if (k <= 0.0f) k = 0.0f;
    if (1.0f <= k) k = 1.0f;
    dist *= k;
    if (dist <= 0x1.0624dcp-10f) dist = 0x1.0624dcp-10f;
    if (100000.0f <= dist) dist = 100000.0f;
    f32 nearest = func_0036EDB0(fov);
    if (dist < nearest) dist = nearest;
    fov /= base;
    M2C_FIELD(self, f32 *, 0x8) = dist;
    M2C_FIELD(self, f32 *, 0xC) = fov;
    M2C_FIELD(self, f32 *, 0x34) = ang.X();
    M2C_FIELD(self, f32 *, 0x38) = ang.Y();
    M2C_FIELD(self, f32 *, 0x3C) = ang.Z();
    M2C_FIELD(self, f32 *, 0x28) = -eye.X();
    M2C_FIELD(self, f32 *, 0x2C) = -eye.Y();
    M2C_FIELD(self, f32 *, 0x30) = -eye.Z();
    if (0.0f < M2C_FIELD(path, f32 *, 0xC)) flags = 0x2000;
    if (0.0f < M2C_FIELD(path, f32 *, 0x10)) flags |= 0x4000;
    if (0.0f < M2C_FIELD(path, f32 *, 0x14)) flags |= 0x8000;
    M2C_FIELD(self, s32 *, 0x184) = 0;
    M2C_FIELD(self, s32 *, 0xEC) = flags;
    M2C_FIELD(self, s32 *, 0x188) = 0;
    if (done)
        M2C_FIELD(self, s32 *, 0xE8) = 3;
    return 1;
}
