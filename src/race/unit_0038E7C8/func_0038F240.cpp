#include "race/light_selection.h"

extern "C" float func_003983E0(void *, float, float);
extern "C" void func_004523E8(float, float, float, float);
extern "C" void func_00452408(float);

extern "C" void func_0038F240(ModelLights *self)
{
    float t = func_003983E0(self->table, self->lightA, self->lightB);
    CourseLightTable *v = self->table;
    float inv = 1.0f / v->colorScale;
    func_004523E8(v->groundColor.f[0] * inv, v->groundColor.f[1] * inv, v->groundColor.f[2] * inv, v->groundColor.f[3]);
    func_00452408(t);
}
