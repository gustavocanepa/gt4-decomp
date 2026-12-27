/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/light_selection.h"

extern "C" void func_0038E7C8(f32 *, f32 *, f32) throw();
extern "C" void func_004523B0(f32, f32, f32);
extern "C" void func_004523E8(f32, f32, f32, f32);
extern "C" void func_00452408(f32);

extern "C" void func_0038F168(ModelLights *self, s32 idx) {
    f32 tmp[4];
    if (self->selected != 0) {
        CourseLightTable *table = self->table;
        f32 neg = -table->lightScale;
        func_0038E7C8(tmp, self->units[idx].color[3].f, 1.0f / table->colorScale);
        func_004523B0(self->units[idx].direction.f[0] * neg, self->units[idx].direction.f[1] * neg, self->units[idx].direction.f[2] * neg);
        func_004523E8(tmp[0], tmp[1], tmp[2], tmp[3]);
        func_00452408(1.0f);
    } else {
        func_0038F240(self);
    }
}
