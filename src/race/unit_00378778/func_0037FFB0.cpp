/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_0037FFB0: free (photo-mode style) camera update from the pad (inferred).
 * Reads the pad state: raises/lowers the camera, zooms between the target's limits
 * (falling back to the start zoom when func_00380C50 rejects it), pans the orbit
 * yaw/pitch in screen space rotated by the roll, rolls within +-90 degrees, latches
 * the per-edge "limit held" flags (playing a sound on a new clamp), steps the
 * distance/height/angle/speed settings, then writes the camera position, orbit and
 * view vectors back to self and the target and rebuilds the view matrix.
 * Always returns 1.
 */
#include "types.h"
#include "m2c_macros.h"

struct Vec4 {
    f32 x, y, z, w;
    f32 &X() { return x; }
    f32 &Y() { return y; }
    f32 &Z() { return z; }
} __attribute__((aligned(16)));
struct Mat4 { f32 m[16]; } __attribute__((aligned(16)));

struct VEntry {
    short delta;
    short index;
    void (*fn)(...);
};

extern char D_0069FBF0[];

extern "C" f32 func_0036F6A0(void *ramp, int active, f32 scale);
extern "C" f32 func_0036EB58(f32);
extern "C" f32 func_0036EA50(void *) throw();
extern "C" f32 func_0036EA98(void *) throw();
extern "C" s32 func_0036F600(s32);
extern "C" s32 func_0036F628(s32);
extern "C" f32 func_0036F650(s32);
extern "C" f32 func_0036F678(s32);
extern "C" s32 func_00380C50(void *self, s32 scene, void *target, f32 zoom);
extern "C" f32 func_0037FF48(f32 a, f32 b);
extern "C" f32 func_0037FEE0(f32 value, f32 size, s32 *lo, s32 *hi, f32 min, f32 max);
extern "C" s32 func_0037F640(void *ctx, Vec4 *pos, void *view, Vec4 *out, f32 height);
extern "C" void func_0037F4E0(void *ctx, Vec4 *pos, void *m, f32 *len0, f32 *len1, Vec4 *out);
extern "C" s32 func_0037FA38(void *ctx, Vec4 *a, Vec4 *b);
extern "C" s32 func_0037F7F0(void *ctx, Vec4 *pos, void *view, Vec4 *out);
extern "C" f32 func_003FD3D8(s32 scene, Mat4 *m, void *view, f32 a, f32 b, f32 c, f32 d);
extern "C" void func_004857C8(const char *);
extern "C" void *func_005A48D8(void *, s32, s32);
extern "C" f32 func_0057D2B8(f32) throw();
extern "C" f32 func_0057D1F0(f32);
extern "C" void func_005F5040(void *src, void *dst);
extern "C" void *func_005F5230(void *a, void *b);
extern "C" void *func_005F5268(void *a, void *b);
extern "C" void func_004A0690();
extern "C" void func_004A53F8();
extern "C" void func_004A7454();
extern "C" void func_004A79D8(f32);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7550(void *);
extern "C" void func_004A5400();
extern "C" void func_004A06F0();

struct CamLimits { char pad[0x1C0]; s32 held[4]; };
static inline s32 same(s32 v) { return v; }
static inline f32 fabsf(f32 x) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }
#define FLAGS(self) M2C_FIELD(self, s64 *, 0x1B8)

static inline void setView(char *self, Vec4 &orbit, Vec4 &pos, f32 bank, f32 *lookX, f32 *lookY, f32 *px, f32 *py2, f32 *pz2) {
    M2C_FIELD(self, f32 *, 0x34) = orbit.x;
    M2C_FIELD(self, f32 *, 0x38) = orbit.y;
    M2C_FIELD(self, f32 *, 0x28) = -pos.X();
    M2C_FIELD(self, f32 *, 0x2C) = -pos.Y();
    M2C_FIELD(self, f32 *, 0x30) = -pos.Z();
    M2C_FIELD(self, f32 *, 0x3C) = bank;
    *lookX = orbit.x + M2C_FIELD(self, f32 *, 0x1A0);
    *lookY = orbit.y + M2C_FIELD(self, f32 *, 0x1A4);
    M2C_FIELD(self, f32 *, 0xA8) = bank;
    *px = -pos.X();
    *py2 = -pos.Y();
    *pz2 = -pos.Z();
}

extern "C" s32 func_0037FFB0(char *self, s32 unused, char *pad, char *ctx, char *subject) {
    Vec4 pos;
    Vec4 base;
    Vec4 orbit;
    s32 lo, hi;
    s32 limit[4];
    f32 len0, len1;
    Vec4 v60;
    Vec4 v70;
    Mat4 view;

    Vec4 *home = &base;
    Vec4 *cur = &pos;
    Vec4 *o = &orbit;
    s32 sound = 0;
    char *target = M2C_FIELD(self, char **, 0x184);
    char *targetPos = target + 4;
    f32 zoom = M2C_FIELD(target, f32 *, 0x40);
    f32 maxZoom = M2C_FIELD(target, f32 *, 0x1C);
    char *targetOrbit = target + 0x34;
    f32 startZoom;
    func_005F5040(targetPos, &pos);
    startZoom = zoom;
    func_005F5040(targetOrbit, &orbit);
    func_005F5040(self + 0x188, home);

    if (M2C_FIELD(pad, u8 *, 0x52)) {
        if (M2C_FIELD(target, f32 *, 0x58) < 0.5f)
            M2C_FIELD(target, f32 *, 0x58) = 1.0f;
        else
            M2C_FIELD(target, f32 *, 0x58) = 0.0f;
    }

    /* height */
    s8 lift = M2C_FIELD(pad, s8 *, 0x4C);
    f32 &height = cur->y;
    f32 y = height;
    y += func_0036F6A0(self + 0x1B6, lift != 0, 0.05f) * (f32)lift;
    if (y < M2C_FIELD(target, f32 *, 0x2C))
        y = M2C_FIELD(target, f32 *, 0x2C);
    if (M2C_FIELD(target, f32 *, 0x30) < y)
        y = M2C_FIELD(target, f32 *, 0x30);

    /* zoom */
    s32 zoomClamped = 0;
    f32 zoomIn = M2C_FIELD(pad, f32 *, 0x48) * 0.05f;
    height = y;
    f32 rate = func_0036F6A0(self + 0x1B4, zoomIn != 0.0f, fabsf(zoomIn)) + 1.0f;
    if (zoomIn < 0.0f)
        zoom = zoom / rate;
    else
        zoom = zoom * rate;
    if (zoom < M2C_FIELD(target, f32 *, 0x68)) {
        zoom = M2C_FIELD(target, f32 *, 0x68);
        zoomClamped = 1;
    }
    if (maxZoom < zoom) {
        zoom = maxZoom;
        zoomClamped = 1;
    }
    if (zoomClamped)
        sound = M2C_FIELD(self, u8 *, 0x1BC) == 0;
    FLAGS(self) = (FLAGS(self) & 0xFFFFFF00FFFFFFFFLL) | ((s64)zoomClamped << 32);

    if (!func_00380C50(self, M2C_FIELD(ctx, s32 *, 0x10), subject, zoom) && !M2C_FIELD(target, u8 *, 0x6C)) {
        if (M2C_FIELD(target, f32 *, 0x68) < zoom)
            M2C_FIELD(target, f32 *, 0x68) = zoom;
        M2C_FIELD(target, s32 *, 0x6C) = (M2C_FIELD(target, s32 *, 0x6C) & ~0xFF) | 1;
        zoom = startZoom;
    }
    f32 fov;
    f32 x;
    f32 panX;
    f32 panXBase;
    f32 moveX;
    f32 moveY;
    f32 pitch;
    if (zoom < startZoom)
        M2C_FIELD(target, u8 *, 0x6D) = 0;
    /* pan origin: the orbit's x, written back before the pan */
    x = o->x;
    pitch = orbit.y;
    orbit.x = x;
    panX = x;
    panXBase = o->x;
    moveX = 0.0f;
    fov = M2C_FIELD(self, f32 *, 0x1AC);
    moveY = 0.0f;
    f32 yaw = func_0036EB58(pitch);
    f32 stickY = M2C_FIELD(pad, f32 *, 0x40);
    char *panRamp = self + 0x1B0;
    s32 panning = 0;
    zoomIn = M2C_FIELD(pad, f32 *, 0x3C);
    f32 roll = orbit.Z();
    f32 startRoll = o->z;
    if (zoomIn != 0.0f)
        panning = 1;
    else if (stickY != 0.0f)
        panning = 1;
    s32 rollClamped = 0;
    f32 rollRest = 0.0f;
    f32 speed = func_0036F6A0(panRamp, panning, 2.0f);
    f32 delta = rollRest;
    f32 rollIn = M2C_FIELD(pad, f32 *, 0x44);
    f32 rollStep = 0.0f;
    if (rollIn != 0.0f)
        rollStep = rollIn;
    speed = speed * zoom / 60.0f;
    moveX += speed * zoomIn;
    moveY += speed * stickY;
    rollStep = func_0036F6A0(self + 0x1B2, rollIn != 0.0f, 2.0f) * rollIn;
    if (rollIn != 0.0f) {
        if (startRoll == 0.0f) {
            if (M2C_FIELD(self, s8 *, 0x1B8) <= 0) {
                x = startRoll + rollStep;
                roll = x;
            }
            else
                M2C_FIELD(self, s8 *, 0x1B8)--;
        } else {
            delta = startRoll + rollStep;
            roll = delta;
            s32 crossed = func_0037FF48(startRoll, roll) != 0.0f;
            if (crossed) {
                roll = 0.0f;
                M2C_FIELD(self, s8 *, 0x1B8) = 30;
            } else {
                M2C_FIELD(self, s8 *, 0x1B8) = 0;
            }
        }
    } else {
        M2C_FIELD(self, s8 *, 0x1B8) = 0;
    }
    if (roll < -90.0f) {
        roll = -90.0f;
        rollClamped = 1;
    }
    if (90.0f < roll) {
        roll = 90.0f;
        rollClamped = 1;
    }
    if (rollClamped && M2C_FIELD(self, u8 *, 0x1BD) == 0)
        sound = 1;
    FLAGS(self) = (FLAGS(self) & 0xFFFF00FFFFFFFFFFLL) | ((s64)rollClamped << 40);

    s32 force = 0;
    if (zoom != startZoom || M2C_FIELD(self, s32 *, 0x1DC) != 0)
        force = 1;
    delta = 0.0f;
    startRoll = 0.0f;
    func_005A48D8(limit, 0, 0x10);
    s32 *downHeld = &limit[2];
    s32 *upHeld = &limit[3];
    f32 angle = -roll * 0x1.921fb4p+1f / 180.0f;
    f32 s = func_0057D2B8(angle);
    f32 c = func_0057D1F0(angle);
    f32 dx = moveX * c + moveY * s;
    f32 cy = moveY * c;
    f32 dy = moveX * -s + cy;

    if (dx != 0.0f || force) {
        f32 half = maxZoom * fov * 0.5f;
        M2C_FIELD(target, u8 *, 0x6D) &= 0xFC;
        panX = func_0037FEE0(panXBase + dx, zoom * fov, &lo, &hi, -half, half);
        if (lo) {
            M2C_FIELD(target, u8 *, 0x6D) |= 1;
            limit[0] = dx < 0.0f;
        }
        if (hi) {
            M2C_FIELD(target, u8 *, 0x6D) |= 2;
            limit[1] = 0.0f < dx;
        }
    }
    if (dy != 0.0f || force) {
        M2C_FIELD(target, u8 *, 0x6D) &= 0xF3;
        yaw = func_0037FEE0(yaw + dy, zoom, &lo, &hi, M2C_FIELD(target, f32 *, 0x24), M2C_FIELD(target, f32 *, 0x28));
        if (lo) {
            M2C_FIELD(target, u8 *, 0x6D) |= 4;
            *downHeld = dy < 0.0f;
        }
        if (hi) {
            M2C_FIELD(target, u8 *, 0x6D) |= 8;
            *upHeld = 0.0f < dy;
        }
    }
    CamLimits *lim = (CamLimits *)self;
    for (int i = 0; i < 4; i++) {
        if (limit[i] && lim->held[i] == 0)
            sound = 1;
        lim->held[i] = limit[i];
    }
    x = panX;
    orbit.x = x;
    orbit.y = yaw;
    orbit.Z() = roll;
    if (sound)
        func_004857C8(D_0069FBF0);
    s8 distStep = M2C_FIELD(pad, s8 *, 0x50);

    /* settings */
    s32 distSet = M2C_FIELD(target, s32 *, 0x48) + distStep;
    if (distSet <= 0) distSet = 0;
    if (distSet >= 15) distSet = same(15);
    M2C_FIELD(target, s32 *, 0x48) = distSet;
    M2C_FIELD(self, s32 *, 0x150) = func_0036F600(distSet);
    s32 heightSet = M2C_FIELD(target, s32 *, 0x4C) + M2C_FIELD(pad, s8 *, 0x51);
    if (heightSet <= 0) heightSet = 0;
    if (heightSet >= 18) heightSet = same(18);
    M2C_FIELD(target, s32 *, 0x4C) = heightSet;
    M2C_FIELD(self, s32 *, 0x154) = func_0036F628(heightSet);
    s32 angleSet = M2C_FIELD(target, s32 *, 0x50) + M2C_FIELD(pad, s8 *, 0x4E);
    if (angleSet <= 0) angleSet = 0;
    if (angleSet >= 20) angleSet = same(20);
    M2C_FIELD(target, s32 *, 0x50) = angleSet;
    M2C_FIELD(self, f32 *, 0x158) = func_0036F650(angleSet);
    s32 speedSet = M2C_FIELD(target, s32 *, 0x54) + M2C_FIELD(pad, s8 *, 0x4F);
    if (speedSet <= 0) speedSet = 0;
    if (speedSet >= 10) speedSet = same(10);
    M2C_FIELD(target, s32 *, 0x54) = speedSet;
    M2C_FIELD(self, f32 *, 0x15C) = func_0036F678(speedSet);
    FLAGS(self) &= (s64)(s32)0xFFFF00FF;
    if (M2C_FIELD(pad, u8 *, 0x54)) {
        FLAGS(self) = (FLAGS(self) & (s64)(s32)0xFFFF00FF) | 0x100;
        f32 h = M2C_FIELD(subject, f32 *, 0x50);
        if (h < 0.1f)
            h = 0.1f;
        f32 *dist = (f32 *)(self + 8);
        f32 *dist2 = (f32 *)(self + 0x74);
        char *viewM = self + 0x100;
        *dist = h;
        *dist2 = h;
        M2C_FIELD(target, s32 *, 0x6C) = (M2C_FIELD(target, s32 *, 0x6C) & 0xFFFFFF) | 0x1000000;
        M2C_FIELD(target, f32 *, 0x44) = h;
        M2C_FIELD(target, s32 *, 0x70) &= ~0xFF;
        if (func_0037F640(ctx, &pos, viewM, (Vec4 *)limit, h)) {
            func_005F5040(limit, target + 0x5C);
            M2C_FIELD(target, s32 *, 0x70) = (M2C_FIELD(target, s32 *, 0x70) & ~0xFF) | 1;
        }
    }
    s64 keepA = (s32)0xFF00FFFF;
    s64 keepB = 0xFFFFFFFF00FFFFFFLL;
    FLAGS(self) &= keepA;
    FLAGS(self) &= keepB;
    u8 both;
    if (M2C_FIELD(pad, u8 *, 0x55)) {
        FLAGS(self) = (FLAGS(self) & keepA) | 0x10000;
        both = M2C_FIELD(pad, u8 *, 0x56);
    } else {
        both = M2C_FIELD(pad, u8 *, 0x56);
    }
    if (both) {
        FLAGS(self) = (FLAGS(self) & keepA) | 0x10000;
        FLAGS(self) = (FLAGS(self) & keepB) | 0x1000000;
    }

    f32 *dist = (f32 *)(self + 8);
    f32 *dist2 = (f32 *)(self + 0x74);
    char *viewM = self + 0x100;
    f32 *px = (f32 *)(self + 0x94);
    f32 *py2 = (f32 *)(self + 0x98);
    f32 *pz2 = (f32 *)(self + 0x9C);
    f32 *lookX = (f32 *)(self + 0xA0);
    f32 *lookY = (f32 *)(self + 0xA4);
    f32 tilt = orbit.Z() + M2C_FIELD(target, f32 *, 0x58) * 90.0f;
    func_005F5040(&pos, targetPos);
    func_005F5040(&orbit, targetOrbit);
    M2C_FIELD(target, f32 *, 0x40) = zoom;
    M2C_FIELD(self, f32 *, 0xC) = zoom;
    *dist = M2C_FIELD(target, f32 *, 0x44);
    *dist2 = M2C_FIELD(target, f32 *, 0x44);
    M2C_FIELD(self, s32 *, 0x1E0) = M2C_FIELD(pad, s8 *, 0x57);
    M2C_FIELD(self, s32 *, 0x1E4) = M2C_FIELD(target, s8 *, 0x6D);
    M2C_FIELD(self, f32 *, 0x1E8) = tilt;
    M2C_FIELD(self, f32 *, 0x160) = M2C_FIELD(target, f32 *, 0x58);
    M2C_FIELD(self, s64 *, 0x168) = (M2C_FIELD(self, s64 *, 0x168) & 0xFFFFFF00FFFFFFFFLL) | 0x100000000LL;
    func_005F5230(&orbit, target + 0x10);

    setView(self, orbit, pos, tilt, lookX, lookY, px, py2, pz2);
    func_004A0690();
    func_004A53F8();
    func_004A7454();
    func_004A79D8(tilt);
    func_004A7988(orbit.y);
    func_004A79B0(orbit.x);
    func_004A7844(-pos.X(), -pos.Y(), -pos.Z());
    func_004A7550(viewM);
    func_004A5400();
    func_004A06F0();
    M2C_FIELD(self, s32 *, 0xEC) = 0x4000;

    if (M2C_FIELD(target, u8 *, 0x6F)) {
        if (M2C_FIELD(target, u8 *, 0x70)) {
            Vec4 *off = (Vec4 *)limit;
            func_0037F4E0(ctx, &pos, target + 0x5C, &len0, &len1, off);
            *dist = len0;
            *dist2 = len1;
            *lookX = orbit.X() + off->X();
            *lookY = orbit.Y() + off->Y();
            if (M2C_FIELD(self, u8 *, 0x1BB)) {
                Vec4 *from = &v70;
                Vec4 *dir = &v60;
                func_005F5040(&pos, from);
                dir->X() = M2C_FIELD(self, f32 *, 0x108);
                dir->Y() = M2C_FIELD(self, f32 *, 0x118);
                dir->Z() = M2C_FIELD(self, f32 *, 0x128);
                f32 k = -len0;
                dir->X() *= k;
                dir->Y() *= k;
                dir->Z() *= k;
                func_005F5230(dir, &pos);
                if (func_0037FA38(ctx, from, dir)) {
                    func_005F5268(dir, from);
                    *lookX = func_0036EA98(dir);
                    *lookY = func_0036EA50(dir);
                    *px = -from->X();
                    *py2 = -from->Y();
                    *pz2 = -from->Z();
                    *dist2 = len0;
                }
            }
        } else {
            *lookX = orbit.x;
            *lookY = orbit.y;
        }
    } else {
        s32 scene = M2C_FIELD(ctx, s32 *, 0x10);
        if (scene) {
            f32 fovScale = (f32)M2C_FIELD(self, s32 *, 0x150) / 100.0f;
            f32 aspect = M2C_FIELD(self, f32 *, 0x1AC);
            VEntry *e = (VEntry *)(*(char **)self + 0x60);
            ((void (*)(char *))e->fn)(self + e->delta);
            VEntry *e2 = (VEntry *)(*(char **)self + 0x78);
            ((void (*)(char *, Mat4 *, char *))e2->fn)(self + e2->delta, &view, subject);
            f32 h = func_003FD3D8(scene, &view, viewM, fovScale, 35.0f, aspect, 0x1.111110p-10f);
            *dist = h;
            *dist2 = h;
            M2C_FIELD(target, f32 *, 0x44) = h;
            Vec4 *off = (Vec4 *)limit;
            if (func_0037F7F0(ctx, &pos, viewM, off)) {
                *lookX = orbit.X() + off->X();
                *lookY = orbit.Y() + off->Y();
            }
        }
    }
    M2C_FIELD(self, s32 *, 0x1DC) = 0;
    return 1;
}
