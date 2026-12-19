/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 4 of 75 instructions differ, FP register numbers only. Not part of the build.
 * The product values[i] * b[axle] and g->c[k] swap $f0/$f1 in the inner block. */
typedef unsigned char u8;

struct Gains { float a[2], b[2], c[4], d[4], e[4]; };
struct Layout { u8 pad0; u8 count; u8 pad2[0x12]; u8 axle[8]; u8 side[8]; };
struct Wheel { u8 pad[0x64]; float load; u8 pad2[0xEC - 0x68]; };
struct Car {
    u8 pad[0x10];
    void *data;
    u8 pad2[0x164 - 0x14];
    Wheel wheels[4];
};

extern "C" Layout *func_00359510(void *);

extern "C" void func_003F9340(Car *car, Gains *g, float *values)
{
    Layout *info = func_00359510(car->data);
    for (int i = 0; i < info->count; i++) {
        unsigned a = info->axle[i];
        if (a < 2) {
            Wheel *w = &car->wheels[i];
            w->load *= g->a[a];
            values[i] *= g->b[a];
            unsigned b = info->side[i];
            if (b < 2) {
                int k = (u8)(b | (a << 1));
                values[i] *= g->c[k];
                w->load *= g->d[k];
                w->load += g->e[k];
                if (w->load > 1.0f)
                    w->load = 1.0f;
            }
        }
    }
}
