/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Per-wheel steering update (race unit 003F7150). Three passes over the car's wheels
 * (spec->count entries of 0xEC bytes at self+0x164):
 *   1. target angle from func_003F7CA8 or, for spec type 1, func_003F7E20;
 *   2. when the steering settings (D_00845BF0) are enabled, a damped spring towards a target
 *      chosen by mode and surface, with optional scaling of the limit/force, then clamped;
 *   3. when the global assist (D_00620AF0) is on, a second spring driven by the curves in
 *      D_00620B00, added onto the wheel angle.
 */
struct Settings {
    int mode;
    int scaleMode;
    float limit[2];
    float spring[2];
    float damper[2];
};
struct Curve { char pad[0x1C]; };
struct Global {
    float f0;
    float limit;
    float spring;
    float damper;
    char pad10[0x14];
    Curve c1;
    Curve c2;
};
struct Spec {
    unsigned char type;
    unsigned char count;
    char pad2[6];
    unsigned char ratio[4];
    char padC[0x20];
    unsigned char axle[4];
};
struct Param { char pad0[0x1040]; float max[4]; float base[2]; float gain[2]; };
struct Wheel {
    float angle;
    char pad4[0x14];
    float vel;
    float pos;
    char pad20[8];
    float f28;
    char pad2C[4];
    float f30;
    char pad34[0x18];
    float f4C;
    char pad50[0x10];
    float f60;
    char pad64[4];
    float f68;
    char pad6C[0x1D];
    unsigned char surface;
    char pad8A[0x42];
    float cVel;
    float cAcc;
    char padD4[0x18];
};
struct History { float v[24]; };
struct Sub { char pad0[0x468]; float f468; };
struct Obj6DC { char pad0[0x10]; float speed; float get() const { return speed; } };

extern Settings D_00845BF0;
extern unsigned char D_00620288[];
extern unsigned char D_00620AF0;
extern Global D_00620B00;

extern "C" Spec *func_00359510(Param *);
extern "C" float func_00359568(float, void *);
extern "C" float func_0036CC40(float, float);
extern "C" float func_0036CCD8(float, float, float, float);
extern "C" int func_003F7C80(void);
struct SteeringParam;
extern "C" float func_003F7CA8(float, float, SteeringParam *, int);
extern "C" float func_003F7E20(void *, int);
extern "C" void func_0040CC58(void *);

#define WH(s, i) (((Wheel *)((char *)(s) + 0x164))[i])
#define F(s, o) (*(float *)((char *)(s) + (o)))

extern "C" void func_003F7EA8(char *self)
{
    Sub *sub = (Sub *)(self + 0x104);
    Param *param = *(Param **)(self + 0x10);
    Spec *spec = func_00359510(param);
    int i;
    Wheel *w;

    for (i = 0; i < spec->count; i++) {
        w = &WH(self, i);
        if (spec->type != 1) w->angle = func_003F7CA8(sub->f468, 0.0f, (SteeringParam *)param, i);
        else w->angle = func_003F7E20(self, i);
    }
    func_0040CC58(self);
    if (func_003F7C80() != 0) {
        for (i = 0; i < spec->count; i++) {
            w = &WH(self, i);
            float dt = F(self, 0x54C);
            int k = spec->axle[i];
            int locked = D_00620288[w->surface] == 1;
            float target;
            if (func_003F7C80() != 2) {
                if (locked) target = 0.0f;
                else if (w->f60 == 0.0f) {
                    target = w->pos - (w->angle - ((History *)(self + 0x890))->v[i + 20]) * 0.5f;
                    float lim = D_00845BF0.limit[k];
                    if (target < -lim) target = -lim;
                    else if (lim < target) target = lim;
                } else if (w->f28 < 0.0f) {
                    target = func_0036CC40(w->f30 - 3.14159265f, w->angle) * 0.5f;
                } else {
                    target = (w->f30 - w->angle) * 0.5f;
                }
            } else {
                if (locked) target = w->angle;
                else if (w->f60 == 0.0f) target = w->pos;
                else if (w->f28 < 0.0f) target = func_0036CCD8(0.5f, w->f30 - 3.14159265f, 0.5f, w->angle);
                else target = (w->f30 + w->angle) * 0.5f;
            }
            float vel = w->vel;
            float pos = w->pos;
            float acc = D_00845BF0.spring[k] * (target - pos) - D_00845BF0.damper[k] * vel;
            float lim = D_00845BF0.limit[k];
            float scale = 1.0f;
            int sm = D_00845BF0.scaleMode;
            if (sm != 0) scale = w->f4C * (float)spec->ratio[k] / param->max[k];
            switch (sm) {
            case 1: lim *= scale; break;
            case 2: acc *= scale; break;
            case 3: lim *= scale; acc *= scale; break;
            }
            float nv = vel + acc * dt;
            w->vel = nv;
            w->pos = pos + nv * dt;
            if (func_003F7C80() != 2) {
                if (lim < w->pos) {
                    w->pos = lim;
                    w->vel = 0.0f;
                } else if (w->pos < -lim) {
                    w->pos = -lim;
                    w->vel = 0.0f;
                }
            } else {
                float d = w->pos - w->angle;
                if (lim < d) {
                    w->vel = 0.0f;
                    w->pos = w->angle + lim;
                } else if (d < -lim) {
                    w->vel = 0.0f;
                    w->pos = w->angle - lim;
                }
            }
        }
    }
    if (D_00620AF0 != 0) {
        for (i = 0; i < spec->count; i++) {
            int k = spec->axle[i];
            w = &WH(self, i);
            float v = 0.0f;
            float zero = 0.0f;
            float g = w->f68 * param->gain[k];
            float base = param->base[k];
            base += func_00359568(((Obj6DC *)(self + 0x6DC))->get(), &D_00620B00.c1);
            float dz = func_00359568(base, &D_00620B00.c2);
            if (g >= v) {
                v = g - dz;
                if (v < zero) v = zero;
            } else {
                v = g + dz;
                if (zero < v) v = zero;
            }
            if (v != zero) {
                v *= func_00359568(base, (char *)&D_00620B00 + 0x54);
                float lim = D_00620B00.limit;
                if (lim < v) v = lim;
                else if (v < -lim) v = -lim;
                if (k == 1) v = -v;
            }
            float cv = w->cVel;
            g = D_00620B00.spring * (v - cv) - D_00620B00.damper * w->cAcc;
            float dt = F(self, 0x54C);
            float ca = w->cAcc + g * dt;
            w->cAcc = ca;
            cv = cv + ca * dt;
            w->cVel = cv;
            w->angle = w->angle + cv;
        }
    }
}
