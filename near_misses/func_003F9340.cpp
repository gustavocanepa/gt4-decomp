/* NOT MATCHING: 3 of 75 instructions differ. Not part of the build.
 * D123: one register choice left (oracle: certified up to allocation, decision distance 1): the
 * out[i] * gripScale[k] product and the gripScale load swap $f0/$f1. Writing that product as
 * gripScale[k] * out[i] gives 3 (out[i] * gripScale[k] is 4); other operand orders, a float *o
 * cursor, an int k or axle * 2 + side, and the load scale/bias as one expression are 3-68. */
/* Scales each wheel's load by the layout tables: per wheel, map[2] picks the axle factor and
 * map[3] the side; both known gives an extra scale/offset pair, clamped to 1.0. */
typedef unsigned char u8;

struct Row { u8 axle[8]; u8 side[8]; };
struct Layout { u8 pad0; u8 count; u8 pad2[2]; Row rows[2]; };
struct Table {
    float axle[2];      /* 0x00 */
    float grip[2];      /* 0x08 */
    float gripScale[4]; /* 0x10, indexed by side | axle * 2 */
    float loadScale[4]; /* 0x20 */
    float loadBias[4];  /* 0x30 */
};
struct Wheel { char pad[0x64]; float load; char pad68[0xEC - 0x68]; };
struct Obj;
struct Car { char pad[0x10]; Obj *spec; char pad14[0x164 - 0x14]; Wheel wheels[4]; };

extern "C" void *func_00359510(Obj *arg0);

extern "C" void func_003F9340(Car *car, Table *t, float *out) {
    Layout *l = (Layout *)func_00359510(car->spec);
    for (int i = 0; i < l->count; i++) {
        u8 axle = l->rows[1].axle[i];
        if (axle < 2) {
            Wheel *w = &car->wheels[i];
            w->load *= t->axle[axle];
            out[i] *= t->grip[axle];
            u8 side = l->rows[1].side[i];
            if (side < 2) {
                u8 k = side | axle << 1;
                out[i] = t->gripScale[k] * out[i];
                w->load *= t->loadScale[k];
                w->load += t->loadBias[k];
                if (w->load > 1.0f)
                    w->load = 1.0f;
            }
        }
    }
}
