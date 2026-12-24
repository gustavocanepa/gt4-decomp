/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_003834A0 (inferred): start of a randomised camera in the CameraSys unit. After the common reset
 * (func_00378CB8) it records mode 0xE and the kind and sets the two unit scales. It draws two random
 * offsets (a point on a circle of radius 1 to 7 in x/z, height 3 to 7), stores the scale (1 when the
 * argument is below 0.01), draws two random drift vectors, the roll (-20 to 20) and the field of view
 * (40 to 70), and clears the time and state flags. func_003837C0 reads the vectors back.
 */
#include "types.h"

struct Vec3 { f32 x, y, z; };

union CamFlags { u64 bits; s32 word[2]; };

struct Camera {
    char pad0[0xC];
    f32 fov;
    char pad10[0xE8 - 0x10];
    s32 active;
    s32 flags;
    char padF0[0x148 - 0xF0];
    s32 mode;
    char pad14C[0x180 - 0x14C];
    char *rng;
    s32 kind;
    char scaleA[0x10];
    char scaleB[0x10];
    char pad1A8[0x2D4 - 0x1A8];
    f32 roll;
    Vec3 offsetA;
    Vec3 offsetB;
    Vec3 driftA;
    Vec3 driftB;
    f32 scale;
    f32 time;
    CamFlags state;
};

extern "C" void func_00378CB8(Camera *);
extern "C" void func_00384908(void *, f32);
extern "C" f32 func_00578598(char *);
extern "C" f32 func_0057D1F0(f32);
extern "C" f32 func_0057D2B8(f32);

/* Random point on a circle in x/z, with a random height. */
static inline void randomOffset(f32 &x, f32 &y, f32 &z, char *rng) {
    f32 radius = func_00578598(rng) * 6.0f + 1.0f;
    f32 angle = func_00578598(rng) * 6.2831853f;
    x = radius * func_0057D1F0(angle);
    z = radius * func_0057D2B8(angle);
    y = func_00578598(rng) * 4.0f + 3.0f;
}

/* Random drift: sideways and forward either way, always upward. */
static inline void randomDrift(f32 &x, f32 &y, f32 &z, char *rng) {
    x = func_00578598(rng) * 1.5f - 0.75f;
    y = func_00578598(rng) * 0.6f + 0.4f;
    z = func_00578598(rng) * 3.0f - 1.5f;
}

extern "C" void func_003834A0(Camera *self, s32 kind, f32 scale) {
    char *rng = self->rng;
    func_00378CB8(self);
    self->mode = 0xE;
    self->kind = kind;
    func_00384908(self->scaleA, 1.0f);
    func_00384908(self->scaleB, 1.0f);
    randomOffset(self->offsetA.x, self->offsetA.y, self->offsetA.z, rng);
    randomOffset(self->offsetB.x, self->offsetB.y, self->offsetB.z, rng);
    if (scale < 0.01f) scale = 1.0f;
    self->scale = scale;
    randomDrift(self->driftA.x, self->driftA.y, self->driftA.z, rng);
    randomDrift(self->driftB.x, self->driftB.y, self->driftB.z, rng);
    self->roll = func_00578598(rng) * 40.0f - 20.0f;
    self->fov = func_00578598(rng) * 30.0f + 40.0f;
    self->state.word[0] = 0;
    self->flags = 0;
    self->active = 1;
    self->time = 0.0f;
    self->state.bits &= 0xFFFFFF00FFFFFFFFULL;
    self->state.bits = (self->state.bits & 0xFFFF00FFFFFFFFFFULL) | 0x10000000000ULL;
}
