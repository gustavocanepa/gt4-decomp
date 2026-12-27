/* compiler: ee-gcc2.96-nsa-nosib */
#include "course_scene.h"
/* Places a camera at a random point around a car: resets the camera (func_00378CB8), picks a random field of view
 * (45 to 70 degrees), and when the context has a collision set, picks a random offset inside the car's bounding size
 * (func_003F37xx), transforms it by the car's matrix, and tries positions on a circle of radius r + 0.1 around it,
 * checking each against the collision set (func_003FE7B0/FE358) before writing the camera position, direction and
 * flags. Built with the nsa-nosib profile; 'rr' and 'rad' are new variables rather than reassignments because that
 * gives the original's float register homes, and the float argument comes last in the helper prototypes. */
#include "types.h"

static inline float sqrt_s(float x) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

struct V3 { f32 x, y, z; f32 &operator[](int i) { return (&x)[i]; } };
static inline void setv(V3 *p, f32 x, f32 y, f32 z) { p->x = x; p->y = y; p->z = z; }

struct Cam {
    char pad0[0xE8];
    s32 xE8;
    s32 xEC;
    char padF0[0x148 - 0xF0];
    s32 x148;
    char pad14C[0x150 - 0x14C];
    s32 x150;
    char pad154[0x168 - 0x154];
    u64 x168;
    char pad170[0x180 - 0x170];
    s32 seed;
    V3 pos;
    V3 dir;
    f32 fov;
};

struct Ctx {
    char pad0[0x60];
    char *list;
    char pad64[0x80 - 0x64];
    CourseScene *coll;
};

static inline void initDir(Cam *c, f32 x, f32 y, f32 z) { c->dir.x = x; c->dir.y = y; c->dir.z = z; }
extern "C" void func_00378CB8(Cam *);
extern "C" void *func_005A48D8(void *, s32, s32);
extern "C" f32 func_00578598(s32);
extern "C" f32 func_003F3708(void *);
extern "C" f32 func_003F3720(void *);
extern "C" f32 func_003F3738(void *);
extern "C" f32 func_003F3748(void *);
extern "C" void func_003FCE70(void *);
extern "C" void func_003FCEA8(void *, V3 *, void *, f32);
extern "C" void func_005F5040(V3 *, V3 *);
extern "C" f32 func_00383D08(f32);
extern "C" f32 func_0057D2B8(f32);
extern "C" f32 func_0057D1F0(f32);
extern "C" f32 func_00344798(void *, f32);
extern "C" f32 func_003447F8(void *, f32);
extern "C" f32 func_00344828(void *, f32);
extern "C" s32 func_003FE7B0(f32, CourseScene *, V3 *, V3 *, V3 *, s32 *);
extern "C" f32 func_003FE358(CourseScene *, V3 *, s32 *);

extern "C" void func_00383D98(Cam *self, Ctx *ctx, s32 idx) {
    s32 seed = self->seed;
    CourseScene *coll = ctx->coll;
    V3 *dir = &self->dir;
    func_00378CB8(self);
    self->x148 = 0xF;
    initDir(self, 0.0f, 0.0f, 1.0f);
    func_005A48D8(&self->pos, 0, 0xC);
    self->fov = func_00578598(seed) * 25.0f + 45.0f;
    if (coll != 0) {
        char *car = *(char **)(*(char **)(*(char **)(ctx->list + 8) + idx * 4) + 0x18);
        f32 a = func_003F3708(car);
        f32 b = func_003F3720(car);
        f32 c = func_003F3748(car);
        f32 d = func_003F3738(car);
        f32 r = sqrt_s(a * a + d * d);
        f32 r2 = sqrt_s(b * b + d * d);
        if (r < r2) r = r2;
        if (r < d) r = d;
        V3 v;
        char mtx[0x20];
        V3 hit;
        V3 out;
        s32 info;
        v[0] = (func_00578598(seed) * d - d * 0.5f) * 0.7f;
        float &vy = v.y;
        vy = func_00578598(seed) * c * 0.4f + 0.4f;
        float &vz = v.z;
        vz = func_00578598(seed) * 1.5f;
        func_003FCE70(mtx);
        func_003FCEA8(mtx, &v, car, 0.0f);
        func_005F5040(&v, dir);
        s32 tries;
        s32 fail;
        f32 rr = r + 0.1f;
        for (tries = 0; tries < 2; tries++) {
            f32 dist = rr + func_00578598(seed) * 0.2f;
            f32 ang;
            if (tries == 0) {
                ang = func_00383D08(func_00578598(seed));
                if (func_00578598(seed) < 0.5f) ang = -ang;
            } else {
                ang = func_00578598(seed) * 120.0f - 60.0f;
            }
            f32 rad = ang * 0x1.921fb4p+1f / 180.0f;
            setv(&v, dist * func_0057D2B8(rad), 0.0f, dist * func_0057D1F0(rad));
            func_003FCEA8(mtx, &v, car, 0.0f);
            setv(&hit, func_00344798(car, 0.0f), func_003447F8(car, 0.0f), func_00344828(car, 0.0f));
            info = *(s32 *)(car + 0x5AC);
            fail = func_003FE7B0(0.15f, coll, &hit, &v, &out, &info) != 0;
            info = -1;
            f32 h = func_003FE358(coll, &out, &info);
            if (info < 0) {
                h = hit.y;
                fail = 1;
            } else {
                h += 0.4f;
                h += func_00578598(seed) * 0.4f;
            }
            self->pos[0] = out[0];
            self->pos[1] = h;
            self->pos[2] = out[2];
            if (!fail) break;
        }
    }
    self->xE8 = 1;
    self->xEC = 0x4000;
    self->x150 = 0x117;
    self->x168 = (self->x168 & 0xFFFFFFFFFF00FFFFULL) | 0x10000;
}
