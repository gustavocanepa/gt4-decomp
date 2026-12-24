/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_003F9340: apply the per-axle and per-corner gains in `g` to each
 * wheel of the car. For every wheel i of the car's layout whose axle index
 * is 0 or 1, the wheel's load is scaled by g->a[axle] and values[i] by
 * g->b[axle]; if its side index is also 0 or 1, the corner index
 * (axle * 2 | side) selects g->c (scales values[i]), g->d (scales the load)
 * and g->e (added to the load), and the load is clamped to at most 1.0.
 * Called from func_003F9870 with its Gains and per-wheel values.
 */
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
        unsigned axle = info->axle[i];
        if (axle < 2) {
            Wheel *w = &car->wheels[i];
            float gain = g->a[axle];
            w->load *= gain;
            gain = g->b[axle];
            values[i] *= gain;
            unsigned side = info->side[i];
            if (side < 2) {
                int corner = (u8)(side | (axle << 1));
                gain = g->c[corner];
                values[i] *= gain;
                gain = g->d[corner];
                w->load *= gain;
                w->load += g->e[corner];
                if (w->load > 1.0f)
                    w->load = 1.0f;
            }
        }
    }
}
