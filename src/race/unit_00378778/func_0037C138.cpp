/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_0037C138 (inferred): per-frame update of a path-driven camera in the CameraSys unit (sibling of
 * func_0037EA78). The path record gives the progress t (by frame counter, or by the car's course
 * distance), two curves of weights and look offsets, the eye, the target (or the car's position plus
 * the attach offset when attached), the field of view (optionally from the target distance) and the
 * roll curve. Spring filters smooth the weights, angles, field of view and range: initialised on the
 * first frame, stepped after. The results go to the camera record and to the view matrix
 * (func_004A79D8.. as in func_00382E30).
 *
 * Source forms that decide the code: vectors are reached through the reference accessors X()/Y()/Z();
 * the filters are read back through Filter::current(), so gcse reuses the filter addresses of the
 * calls; the init calls sit in an if, the step calls follow it; the range factor is 1.0 unless the
 * first random draw is below 0.16.
 */
#include "types.h"

static inline float sqrt_(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

struct V { f32 x, y, z; f32 &X() { return x; } f32 &Y() { return y; } f32 &Z() { return z; } };

/* key table read by func_003DDBC8 */
struct Curve;

struct Path {
    s32 flags;                /* 0x10: progress by frame counter, 0x100: fov from distance, 0x200 */
    f32 start, end;           /* course distances; end is also the duration in seconds */
    f32 f_0C, f_10, f_14;     /* > 0 sets camera flags 0x2000/0x4000/0x8000 */
    char pad18[0x1C];
    Curve *eye[3];
    Curve *target[3];
    Curve *fov;
    Curve *look[3];
    f32 fovMin, fovMax;
    Curve *weight[2];
    Curve *roll;
};

struct Car { char pad0[0x10]; void *model; char pad14[0x20]; f32 courseDist; };

/* spring filter of func_00385058/func_00385098 */
struct Filter { f32 value; char pad4[0x20]; f32 current() { return value; } };
/* angle filter of func_00384E58/func_00384EE8 */
struct AngleFilter { f32 value; char pad4[0x128]; f32 current() { return value; } };

struct Camera {
    char pad0[8];
    f32 dist, fov;
    char pad10[0x18];
    V trans, angles;
    char pad40[0x9C];
    V offset;                 /* added to the car position when attached */
    s32 state;
    s32 flags;
    char padF0[0x10];
    char matrix[0x40];
    s32 frame;
    char pad144[8];
    f32 baseFov;
    char pad150[0x30];
    s32 settled;              /* weights forced to 1 after half the path */
    s32 first;
    s32 f_188;
    char pad18C[4];
    void *course;
    char pad194[4];
    Path *path;
    char pad19C[4];
    s32 attached;
    f32 rollScale;
    char pad1A8[4];
    char *rng;
    AngleFilter yaw, pitch;
    Filter roll, zoom, weightX, weightY, lookX, lookY, range;
};

extern "C" f32 func_0036EA50(void *) throw();
extern "C" f32 func_0036EA98(void *) throw();
extern "C" f32 func_0036EBE8(f32, f32, f32) throw();
extern "C" f32 func_0036EDB0(f32) throw();
extern "C" void func_00384E58(AngleFilter *, char *, f32, f32, f32);
extern "C" void func_00384EE8(AngleFilter *, char *, s32, f32, f32);
extern "C" void func_00385058(Filter *, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00385098(Filter *, f32);
extern "C" f32 RaceCourse__getCourseLength(void *);
extern "C" f32 func_003DDBC8(Curve *, f32);
extern "C" void func_003FC618(Car *, f32 *);
extern "C" void func_003FC7B0(f32 *, Curve **, f32);
extern "C" void func_003FC860(f32 *, Curve **, f32);
extern "C" f32 func_003FC8E8(Path *, f32, s32 *);
extern "C" f32 func_003FC9A0(Path *, s32, s32 *);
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
extern "C" void func_005F5230(f32 *, f32 *);
extern "C" void func_005F5268(f32 *, f32 *);

extern "C" s32 func_0037C138(Camera *self, void *owner, s32 unused, Car *car) {
    V eye;
    V m;
    V d;
    V ang;
    V w;
    V s;
    s32 done;
    f32 roll = 0.0f;
    Path *path = self->path;
    s32 flags = 0;
    f32 base = self->baseFov;
    f32 t;
    switch (path->flags & 0x30) {
    case 0x10:
        t = func_003FC9A0(path, self->frame, &done);
        break;
    case 0:
    default:
        t = func_003FC8E8(path, func_003FD7E0(path->start, path->end,
                                              RaceCourse__getCourseLength(self->course), car->courseDist),
                          &done);
        break;
    }
    if (self->first && 0.5f < t)
        self->settled = 1;
    func_003FC860(&w.X(), path->weight, t);
    if (self->settled) {
        w.X() = 1.0f;
        w.Y() = 1.0f;
        w.Z() = 1.0f;
    }
    func_003FC860(&s.X(), path->look, t);
    if (self->first) {
        func_00385058(&self->weightX, w.X(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        func_00385058(&self->weightY, w.Y(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        func_00385058(&self->lookX, s.X(), 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
        func_00385058(&self->lookY, s.Y(), 70.0f, -20.0f, 1.0f, 2.0f, 150.0f, 150.0f);
    } else {
        func_00385098(&self->weightX, w.X());
        func_00385098(&self->weightY, w.Y());
        func_00385098(&self->lookX, s.X());
        func_00385098(&self->lookY, s.Y());
    }
    w.X() = self->weightX.current();
    w.Y() = self->weightY.current();
    s.X() = self->lookX.current();
    s.Y() = self->lookY.current();
    s32 attached = self->attached;
    if (self->f_188 && (path->flags & 0x200) && self->settled == 0)
        attached = 0;
    if (!attached) {
        func_003FC7B0(&m.X(), path->target, t);
        base = 1.0f;
    } else {
        roll = 0.3f;
        func_003FC618(car, &m.X());
        func_005F5230(&m.X(), &self->offset.X());
    }
    s32 follow = self->attached != 0;
    func_003FC7B0(&eye.X(), path->eye, t);
    func_005F5040(&m.X(), &d.X());
    func_005F5268(&d.X(), &eye.X());
    f32 dist = sqrt_(func_005F5010(&d.X()));
    ang.X() = func_0036EA50(&d);
    ang.Y() = func_0036EA98(&d);
    ang.Z() = 0.0f;
    if (path->roll)
        ang.Z() = func_003DDBC8(path->roll, t);
    f32 lo = path->fovMin;
    f32 hi = path->fovMax;
    f32 raw = func_003DDBC8(path->fov, t);
    f32 fov;
    if (path->flags & 0x100)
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
    if (self->first) {
        func_00384E58(&self->yaw, self->rng, ang.X(), ang.X(), w.X());
        func_00384E58(&self->pitch, self->rng, ang.Y(), ang.Y(), w.Y());
        func_00385058(&self->roll, ang.Z(), 300.0f, -40.0f, 1.0f, 0.0f, 150.0f, 150.0f);
        func_00385058(&self->zoom, fov, 100.0f, -20.0f, 1.0f, 0.0f, 150.0f, 100.0f);
        f32 range = 1.0f;
        if (func_00578598(self->rng) < 0.16f) range = func_00578598(self->rng) - 0.5f;
        func_00385058(&self->range, range, 50.0f, -20.0f, 1.0f, 2.0f, 25.0f, 25.0f);
    }
    func_00384EE8(&self->yaw, self->rng, w.X() <= 1.0f, ang.X(), w.X());
    func_00384EE8(&self->pitch, self->rng, w.Y() <= 1.0f, ang.Y(), w.Y());
    func_00385098(&self->roll, ang.Z());
    func_00385098(&self->zoom, fov);
    func_00385098(&self->range, 2.0f);
    if (follow) {
        ang.X() = self->yaw.current();
        ang.Y() = self->pitch.current();
        ang.Z() = self->roll.current();
    }
    fov = self->zoom.current();
    ang.Z() *= self->rollScale;
    func_004A0690();
    func_004A53F8();
    func_004A7454();
    func_004A79D8(ang.Z());
    func_004A7988(ang.X());
    func_004A79B0(ang.Y());
    func_004A7844(-eye.X(), -eye.Y(), -eye.Z());
    func_004A7550(self->matrix);
    func_004A5400();
    func_004A06F0();
    if (car->model)
        dist = func_003FD260(car->model, self->matrix) + 0.7f;
    f32 k = self->range.current();
    if (k <= 0.0f) k = 0.0f;
    if (1.0f <= k) k = 1.0f;
    dist *= k;
    if (dist <= 0x1.0624dcp-10f) dist = 0x1.0624dcp-10f;
    if (100000.0f <= dist) dist = 100000.0f;
    f32 nearest = func_0036EDB0(fov);
    if (dist < nearest) dist = nearest;
    fov /= base;
    self->dist = dist;
    self->fov = fov;
    self->angles.X() = ang.X();
    self->angles.Y() = ang.Y();
    self->angles.Z() = ang.Z();
    self->trans.X() = -eye.X();
    self->trans.Y() = -eye.Y();
    self->trans.Z() = -eye.Z();
    if (0.0f < path->f_0C) flags = 0x2000;
    if (0.0f < path->f_10) flags |= 0x4000;
    if (0.0f < path->f_14) flags |= 0x8000;
    self->first = 0;
    self->flags = flags;
    self->f_188 = 0;
    if (done)
        self->state = 3;
    return 1;
}
