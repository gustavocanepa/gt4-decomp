/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_0037EA78 (inferred): per-frame update of a fixed trackside camera in the CameraSys unit, the
 * kind that stands at a key point of the course and follows the car through a stretch of track.
 * The key record (+0x194) gives the camera position and the stretch [start, end] in course
 * distance; func_003FD7E0/func_003FC948 turn the car's course distance into the progress through
 * it (blend, 0..1, and a done flag that ends the camera with state 3). A timed camera (+0x198
 * seconds) fades by the frame counter instead. The target is the car's position raised by a curve
 * of blend (+0x228 between +0x244 and +0x248).
 *
 * On the first frame (+0x180) it locates the camera on the course, measures the distance to the
 * course points at start, t and end (func_0037EA08), and picks one of two zoom plans at random
 * (func_003FC758 over the weights at D_006212C0): plan 0 zooms between the field of view that
 * frames the car at start and at end, plan 1 holds the view angle of the closest point. The plan
 * is stored as interpolation keys at +0x1C8.
 *
 * Every frame it then derives the field of view (clamped to 2..70), the turn between the car's
 * heading and the line of sight (clamped to +-0.4, filter +0x53C), the fade scale (filters
 * +0x4F4/+0x518, zero near both ends of the stretch), and runs the pitch/yaw/roll/zoom/range
 * filters (+0x258/+0x384/+0x584/+0x4B0/+0x4D0): initialised on the first frame, stepped after.
 * The results go to the camera record and to the view matrix (func_004A79D8.. as in
 * func_00382E30), and the camera keeps state 0x4000.
 *
 * Source forms that decide the code: the filters are read back through current(self + OFF), so
 * gcse reuses the per-branch addresses of the filter calls; the zoom plan is a switch, and the
 * flag passed to func_00384EE8 is a variable set early (cse reuses it for the case 1 test); the
 * key fields are all read before the position is stored (V::set); fadeEnd is read before its
 * test; one float temporary holds the clamped course position and later the range; the last
 * stores run 8/C, angles, position.
 */
#include "types.h"
#include "m2c_macros.h"

static inline float sqrt_(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" f32 RaceCourse__getCourseLength(void *);
extern "C" f32 RaceCourse__getVPosition(void *, void *);
extern "C" f32 func_0036EA50(void *) throw();
extern "C" f32 func_0036EA98(void *) throw();
extern "C" f32 func_0036EB98(f32, f32) throw();
extern "C" f32 func_0036EBE8(f32, f32, f32) throw();
extern "C" f32 func_0036F778(char *, f32) throw();
extern "C" f32 func_0036F880(char *, f32) throw();
extern "C" f32 func_0036F980(char *, f32) throw();
extern "C" f32 func_0037E908(f32, f32);
extern "C" f32 func_0037E9A8(f32);
extern "C" f32 func_0037EA08(void *, f32, f32 *);
extern "C" void func_00384E58(char *, char *, f32, f32, f32);
extern "C" void func_00384EE8(char *, char *, s32, f32, f32);
extern "C" void func_00385058(char *, f32, f32, f32, f32, f32, f32, f32);
extern "C" void func_00385098(char *, f32);
extern "C" void func_00385190(char *, f32, f32, f32, f32, f32, f32);
extern "C" void func_003851D0(char *, f32);
extern "C" void func_003FC618(char *, f32 *);
extern "C" void func_003FC658(char *, f32 *);
extern "C" s32 func_003FC758(s32, const f32 *, f32);
extern "C" f32 func_003FC948(f32, f32, f32, s32 *);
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
extern "C" void *func_005A48D8(void *, int, unsigned int); /* memset */
extern "C" f32 func_005F5010(f32 *);
extern "C" void func_005F5040(f32 *, f32 *);
extern "C" void func_005F5268(f32 *, f32 *);
extern const f32 D_006212C0[];

struct V { f32 x, y, z; f32 &X() { return x; } f32 &Y() { return y; } f32 &Z() { return z; } void set(f32 ax, f32 ay, f32 az) { x = ax; y = ay; z = az; } };
static inline void set(V *p, f32 x, f32 y, f32 z) { p->X() = x; p->Y() = y; p->Z() = z; }
static inline void copy(V *out, V *in) { func_005F5040(&in->X(), &out->X()); }
/* zoom plan at +0x1C8: count keys of (blend, field of view), read by func_0036F880; the keys are
 * written through self, only the count through the plan pointer */
struct FovKeys { s32 count; struct { f32 at, value; } key[3]; };
static inline f32 current(char *filter) { return *(f32 *)filter; }
struct CoursePos { f32 x, y, z; s32 index; };

extern "C" s32 func_0037EA78(char *self, char *owner, s32 unused, char *car) {
    V pos;
    V carPos;
    V d;
    V ang;
    V sway; /* only x is used: the turn filter's output */
    V scale;
    s32 done;
    V k;
    CoursePos cp;
    V aim;
    f32 start = 0.0f;
    char *key = M2C_FIELD(self, char **, 0x194);
    f32 end = 1.0f;
    f32 lo = 0.0f;
    char *pad = M2C_FIELD(self, char **, 0x184);
    f32 fov = 90.0f;
    f32 t; /* the clamped course position, later the range */
    f32 hi = 1.0f;
    func_005A48D8(&pos, 0, sizeof(pos));
    if (key) {
        start = M2C_FIELD(key, f32 *, 0x10);
        end = M2C_FIELD(key, f32 *, 0x14);
        pos.set(M2C_FIELD(key, f32 *, 4), M2C_FIELD(key, f32 *, 8), M2C_FIELD(key, f32 *, 0xC));
    }
    f32 along = func_003FD7E0(start, end, RaceCourse__getCourseLength(M2C_FIELD(self, void **, 0x18C)), M2C_FIELD(car, f32 *, 0x34));
    f32 blend = func_003FC948(start, end, along, &done);
    f32 fade = blend;
    if (0.0f < M2C_FIELD(self, f32 *, 0x198)) {
        fade = (f32)M2C_FIELD(self, s32 *, 0x140) / (M2C_FIELD(self, f32 *, 0x198) * 60.0f);
        if (fade <= lo) fade = lo;
        if (fade >= hi) fade = hi;
    }
    s32 useGain = 1;
    func_003FC618(car, &carPos.X());
    f32 low = M2C_FIELD(self, f32 *, 0x244);
    f32 high = M2C_FIELD(self, f32 *, 0x248);
    carPos.Y() += (high - low) * func_0036F778(self + 0x228, blend) + low;
    copy(&d, &carPos);
    func_005F5268(&d.X(), &pos.X());
    f32 dist = sqrt_(func_005F5010(&d.X()));
    ang.X() = func_0036EA50(&d);
    ang.Y() = func_0036EA98(&d);
    if (M2C_FIELD(self, s32 *, 0x180)) {
        cp.index = -1;
        cp.x = pos.x;
        cp.y = pos.y;
        cp.z = pos.z;
        char *course = M2C_FIELD(self, char **, 0x188);
        t = RaceCourse__getVPosition(M2C_FIELD(self, void **, 0x18C), &cp);
        k.x = func_0037EA08(course, start, &pos.X());
        k.y = func_0037EA08(course, t, &pos.X());
        k.z = func_0037EA08(course, end, &pos.X());
        if (t <= start) t = start;
        if (end <= t) t = end;
        f32 ratio = (t - start) / (end - start);
        f32 lens = func_0037E9A8(func_00578598(pad));
        f32 angle = 2.0f * func_0057D008(1.0f / (lens * k.y)) / 0x1.1df468p-6f;
        M2C_FIELD(self, f32 *, 0x1F8) = lens;
        M2C_FIELD(self, f32 *, 0x1EC) = t;
        M2C_FIELD(self, f32 *, 0x1F0) = ratio;
        M2C_FIELD(self, f32 *, 0x1F4) = angle;
        s32 mode = func_003FC758(2, D_006212C0, func_00578598(pad));
        M2C_FIELD(self, s32 *, 0x1C4) = mode;
        switch (mode) {
        case 0: {
            FovKeys *keys = (FovKeys *)(self + 0x1C8);
            f32 fovStart = func_0037E908(func_00578598(pad), k.x);
            M2C_FIELD(self, f32 *, 0x1CC) = 0.0f;
            M2C_FIELD(self, f32 *, 0x1D0) = fovStart;
            f32 fovEnd = func_0037E908(func_00578598(pad), k.z);
            M2C_FIELD(self, f32 *, 0x1D4) = 1.0f;
            M2C_FIELD(self, f32 *, 0x1D8) = fovEnd;
            keys->count = 2;
            break;
        }
        case 1: {
            FovKeys *keys = (FovKeys *)(self + 0x1C8);
            f32 fovStart = func_0037E908(func_00578598(pad), k.x);
            M2C_FIELD(self, f32 *, 0x1CC) = 0.0f;
            M2C_FIELD(self, f32 *, 0x1D0) = fovStart;
            M2C_FIELD(self, f32 *, 0x1D4) = ratio;
            M2C_FIELD(self, f32 *, 0x1D8) = angle;
            M2C_FIELD(self, f32 *, 0x1DC) = 1.0f;
            M2C_FIELD(self, f32 *, 0x1E0) = angle;
            keys->count = 3;
            break;
        }
        }
    }
    switch (M2C_FIELD(self, s32 *, 0x1C4)) {
    case 0:
        fov = func_0036F880(self + 0x1C8, blend);
        break;
    case 1:
        fov = M2C_FIELD(self, f32 *, 0x1F4);
        if (along < M2C_FIELD(self, f32 *, 0x1EC))
            fov = func_0036F880(self + 0x1C8, blend);
        break;
    }
    if (fov <= 2.0f) fov = 2.0f;
    if (fov >= 70.0f) fov = 70.0f;
    V *pa = &aim;
    V *pk = &k;
    func_003FC658(car, &pa->X());
    func_005F5268(&pa->X(), &pos.X());
    f32 turn = func_0036EA98(pa);
    copy(pk, &carPos);
    func_005F5268(&pk->X(), &pos.X());
    turn = func_0036EB98(func_0036EA98(pk), turn);
    if (M2C_FIELD(self, s32 *, 0x180)) {
        if (turn <= -0x1.999998p-2f) turn = -0x1.999998p-2f;
        if (turn >= 0x1.999998p-2f) turn = 0x1.999998p-2f;
        func_00385058(self + 0x53C, -turn, 20.0f, -20.0f, 1.0f, 2.0f, 120.0f, 120.0f);
    } else {
        if (turn <= -0x1.999998p-2f) turn = -0x1.999998p-2f;
        if (turn >= 0x1.999998p-2f) turn = 0x1.999998p-2f;
        func_00385098(self + 0x53C, -turn);
    }
    f32 fadeStart = M2C_FIELD(self, f32 *, 0x24C);
    f32 fadeEnd = M2C_FIELD(self, f32 *, 0x250);
    set(&scale, 1.0f, 1.0f, 1.0f);
    if (fadeStart < fade) {
        f32 s = 1.0f - (fade - fadeStart) / (fadeEnd - fadeStart);
        if (s <= 0x1.0624dcp-10f) s = 0x1.0624dcp-10f;
        if (s >= 1.0f) s = 1.0f;
        set(&scale, s, s, s);
    }
    if (0x1.e66666p-1f < blend || blend < 0x1.47ae14p-7f)
        func_005A48D8(&scale, 0, sizeof(scale));
    if (M2C_FIELD(self, s32 *, 0x180)) {
        func_00385058(self + 0x4F4, scale.X(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
        func_00385058(self + 0x518, scale.Y(), 50.0f, -20.0f, 1.0f, 1.5f, 100.0f, 100.0f);
    } else {
        func_00385098(self + 0x4F4, scale.X());
        func_00385098(self + 0x518, scale.Y());
    }
    sway.X() = current(self + 0x53C);
    scale.X() = current(self + 0x4F4);
    scale.Y() = current(self + 0x518);
    ang.Y() -= sway.X() * fov * 0.5f;
    ang.X() = func_0036EBE8(ang.X(), fov, 0x1.333332p-2f);
    if (M2C_FIELD(self, s32 *, 0x180)) {
        func_00384E58(self + 0x258, M2C_FIELD(self, char **, 0x184), ang.X(), ang.X(), scale.X());
        func_00384E58(self + 0x384, M2C_FIELD(self, char **, 0x184), ang.Y(), ang.Y(), scale.Y());
        func_00385058(self + 0x584, M2C_FIELD(self, f32 *, 0x224), 30.0f, -10.0f, 1.0f, 0.0f, 0.0f, 900.0f);
        if (M2C_FIELD(self, s32 *, 0x1C0)) {
            fov *= func_00578598(M2C_FIELD(self, char **, 0x184)) * 15.0f + 3.0f;
            if (fov <= 2.0f) fov = 2.0f;
            if (fov >= 90.0f) fov = 90.0f;
        }
        func_00385190(self + 0x4B0, fov, 100.0f, -20.0f, 1.0f, 0x1.d1eb84p-1f, 0x1.07ae14p+0f);
    } else {
        func_00384EE8(self + 0x258, M2C_FIELD(self, char **, 0x184), useGain, ang.X(), scale.X());
        func_00384EE8(self + 0x384, M2C_FIELD(self, char **, 0x184), useGain, ang.Y(), scale.Y());
        func_00385098(self + 0x584, 0.0f);
        func_003851D0(self + 0x4B0, fov);
    }
    ang.X() = current(self + 0x258);
    ang.Y() = current(self + 0x384);
    ang.Z() = func_0036F980(self + 0x1FC, fade) + current(self + 0x584);
    fov = current(self + 0x4B0);
    if (M2C_FIELD(self, s32 *, 0x180))
        func_00385058(self + 0x4D0, M2C_FIELD(self, f32 *, 0x254), 15.0f, -20.0f, 1.0f, 2.0f, 20.0f, 20.0f);
    else
        func_00385098(self + 0x4D0, 2.0f);
    t = current(self + 0x4D0);
    if (t <= 0.0f) t = 0.0f;
    if (t >= 1.0f) t = 1.0f;
    t *= dist;
    if (t <= 0x1.0624dcp-10f) t = 0x1.0624dcp-10f;
    if (t >= 100000.0f) t = 100000.0f;
    M2C_FIELD(self, f32 *, 0x8) = t;
    M2C_FIELD(self, f32 *, 0xC) = fov;
    M2C_FIELD(self, f32 *, 0x34) = ang.X();
    M2C_FIELD(self, f32 *, 0x38) = ang.Y();
    M2C_FIELD(self, f32 *, 0x3C) = ang.Z();
    M2C_FIELD(self, f32 *, 0x28) = -pos.X();
    M2C_FIELD(self, f32 *, 0x2C) = -pos.Y();
    M2C_FIELD(self, f32 *, 0x30) = -pos.Z();
    copy((V *)(self + 0x1A8), &pos);
    copy((V *)(self + 0x19C), &carPos);
    copy((V *)(self + 0x1B4), &ang);
    func_004A0690();
    func_004A53F8();
    func_004A7454();
    func_004A79D8(ang.Z());
    func_004A7988(ang.X());
    func_004A79B0(ang.Y());
    func_004A7844(-pos.X(), -pos.Y(), -pos.Z());
    func_004A7550(self + 0x100);
    func_004A5400();
    func_004A06F0();
    M2C_FIELD(self, s32 *, 0xEC) = 0x4000;
    M2C_FIELD(self, s32 *, 0x180) = 0;
    if (done)
        M2C_FIELD(self, s32 *, 0xE8) = 3;
    return 1;
}
