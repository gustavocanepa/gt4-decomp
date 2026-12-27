/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/light_selection.h"

extern "C" void func_0038E7C8(float *out, float *in, float scale) throw();
extern "C" void func_00397E38(CourseLightTable *o);
extern "C" void func_00398210(CourseLightTable *o, float a, float b);
extern "C" void func_004A1638(s32 a);
extern "C" void func_004A5BF8(s32 a, s32 b, void *c);
extern "C" void func_004A5CC0(s32 a, void *b);
extern "C" void func_004AB040(s32 a);

extern "C" void func_0038EFF8(ModelLights *self) {
    float tmp[4];
    float inv = 1.0f / self->table->colorScale;
    func_0038E7C8(tmp, self->table->ambient.f, inv);
    func_004A5CC0(0, tmp);
    if (self->selected != 0) {
        s32 id = 0x65;
        s32 i = 0;
        if (self->count > 0) {
            char *p = (char *)self;
            do {
                i++;
                func_004A1638(id);
                func_004A5BF8(id, 0xD, p);
                func_0038E7C8(tmp, (float *)(p + 0x10), inv);
                func_004A5BF8(id, 0, tmp);
                func_0038E7C8(tmp, (float *)(p + 0x20), inv);
                func_004A5BF8(id, 1, tmp);
                func_0038E7C8(tmp, (float *)(p + 0x30), inv);
                func_004A5BF8(id, 4, tmp);
                p += 0x50;
                id++;
            } while (i < self->count);
        }
        if (i < 8) {
            do {
                s32 t = id;
                id++;
                i++;
                func_004AB040(t);
            } while (i < 8);
        }
    } else {
        func_00398210(self->table, self->lightA, self->lightB);
    }
    func_00397E38(self->table);
}
