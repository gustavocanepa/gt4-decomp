/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Resets the motion platform once it has answered: sets the moving (z = -494.95) and fixed (z = 0)
   ends of the six legs, the previous length and command of every leg to -68.0 and the reported
   values to 0, and marks the platform ready. The points are filled in one coordinate at a time,
   from leg 5 and then legs 0 to 4. The constants have float precision in the original. */
#include "types.h"
#include "libstream/motion_platform.h"

extern "C" void func_00556F30(MotionPlatform *self) {
    s32 i;

    self->base[5].x = 0x1.b83ae0p+8f;
    self->base[0].x = -153.0f;
    self->base[1].x = -0x1.1f3ae0p+8f;
    self->base[2].x = -0x1.1f3ae0p+8f;
    self->base[3].x = -153.0f;
    self->base[4].x = 0x1.b83ae0p+8f;
    self->base[5].y = -77.5f;
    self->base[0].y = -420.0f;
    self->base[1].y = -342.5f;
    self->base[2].y = 342.5f;
    self->base[3].y = 420.0f;
    self->base[4].y = 77.5f;
    self->base[5].z = -0x1.eef332p+8f;
    self->base[0].z = -0x1.eef332p+8f;
    self->base[1].z = -0x1.eef332p+8f;
    self->base[2].z = -0x1.eef332p+8f;
    self->base[3].z = -0x1.eef332p+8f;
    self->base[4].z = -0x1.eef332p+8f;

    self->top[5].x = 0x1.1f3ae0p+8f;
    self->top[0].x = 0x1.31fef8p+7f;
    self->top[1].x = -0x1.b83ae0p+8f;
    self->top[2].x = -0x1.b83ae0p+8f;
    self->top[3].x = 0x1.31fef8p+7f;
    self->top[4].x = 0x1.1f3ae0p+8f;
    self->top[5].y = -342.5f;
    self->top[0].y = -420.0f;
    self->top[1].y = -77.5f;
    self->top[2].y = 77.5f;
    self->top[3].y = 420.0f;
    self->top[4].y = 342.5f;
    self->top[5].z = 0.0f;
    self->top[0].z = 0.0f;
    self->top[1].z = 0.0f;
    self->top[2].z = 0.0f;
    self->top[3].z = 0.0f;
    self->top[4].z = 0.0f;

    for (i = 0; i < 6; i++) {
        self->hist[0][i] = -68.0f;
        self->hist[1][i] = -68.0f;
        self->values[i] = 0;
    }
    self->ready = 1;
}
