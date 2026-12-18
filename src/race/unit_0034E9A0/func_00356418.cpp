/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Wheel {
    char p0[0x20];
    float speed;                 /* 0x20 */
    char p1[0x80 - 0x24];
    float slip;                  /* 0x80 */
    float torque;                /* 0x84 */
    char p2[0xEC - 0x88];
};
struct W {
    char p0[0x488];
    float m488;                  /* 0x488 */
    float m48C;                  /* 0x48C */
    char p1[0x494 - 0x490];
    float m494;                  /* 0x494 */
    char p2[0x4FA - 0x498];
    short m4FA;                  /* 0x4FA */
    char p3[0x51C - 0x4FC];
    float m51C;                  /* 0x51C */
    unsigned char m520;          /* 0x520 */
    unsigned char m521;
    unsigned char m522;          /* 0x522 */
};
struct D234 { char p[0x90]; float m90; };
struct Self {
    char p0[0x10];
    char *m10;                   /* 0x10 */
    char p1[0x164 - 0x14];
    Wheel wheel[2];              /* 0x164 */
    char p2[0x104 + sizeof(W) - 0x164 - 2 * sizeof(Wheel)];
};

extern float D_008438C0, D_008438C4, D_008438C8, D_008438D0, D_008438D8, D_008438E0;
extern float D_00843900, D_00843904, D_00843908, D_0084390C, D_00843910;
extern float D_00843914, D_00843918, D_0084391C;

extern "C" float func_00355410(Self *, float) throw();
extern "C" float func_003561D0(Self *) throw();
extern "C" float func_00356168(Self *) throw();
extern "C" float func_00355E88(Self *, float) throw();
extern "C" float func_00356300(Self *) throw();
extern "C" float race__readFloatAt0x658(Self *) throw();
extern "C" float func_00355F08(Self *, float) throw();

static inline void addTorque(Wheel *wh, float t) { wh->torque += t; }

extern "C" void func_00356418(Self *self)
{
    W *w = (W *)((char *)self + 0x104);
    int locked[2];
    float out[2];
    float split[2];
    int i;
    float grip = *(float *)((char *)self + 0x54C);
    D234 *d = (D234 *)(self->m10 + 0x234);

    w->m51C = 0.0f;
    float x = w->m494;
    if (w->m522 == 3)
        x = w->m488;
    float t = func_00355410(self, x) * (float)w->m4FA;
    t = t * 0x1.b7860ep-14f;
    t = t + D_008438C4 * func_003561D0(self);
    t = t * D_00843904;
    t = t / (1.0f - D_00843904);
    float v = t / (D_008438C0 + D_008438C0);
    if (v > 1.0f)
        v = 1.0f;
    else if (v < -1.0f)
        v = -1.0f;
    float lim = func_00356168(self);
    lim = lim + D_00843900 * (1.0f - lim);
    if (lim < v)
        v = lim;

    for (i = 0; i < 2; i++) {
        Wheel *wh = &self->wheel[i];
        float s = wh->speed;
        if (s < 0.0f)
            s = -s;
        locked[i] = s < 0x1.1c71c6p-2f;
        float r = wh->slip;
        if (r < 0.0f)
            r = -r;
        r = r * s * 0x1.065246p-10f;
        if (D_008438E0 < r)
            r = D_008438E0;
        func_00355E88(self, r * grip);
    }

    float k = d->m90 * 0x1.921fb4p+2f * 0x1.399998p+3f * 0x1.661998p+9f / 0x1.610a3cp+5f;
    if (0.0f < v) {
        float cap = D_008438D8 * D_008438C8;
        split[1] = v;
        split[0] = v;
        float big, small;
        float diff = func_00356300(self) * D_0084390C - race__readFloatAt0x658(self) * D_00843908;
        if (diff > 0.0f) {
            diff -= D_00843910;
            if (!(diff < 0.0f)) {
                diff *= 0.5f;
                split[1] = big = v * (diff + 1.0f);
                split[0] = small = v * (1.0f - diff);
                if (big > 1.0f) {
                    split[0] = small - (big - 1.0f);
                    split[1] = 1.0f;
                }
                if (split[0] < -1.0f)
                    split[0] = -1.0f;
            }
        } else if (diff < 0.0f) {
            diff += D_00843910;
            if (!(diff > 0.0f)) {
                diff *= 0.5f;
                split[0] = big = v * (1.0f - diff);
                split[1] = small = v * (diff + 1.0f);
                if (big > 1.0f) {
                    split[1] = small - (big - 1.0f);
                    split[0] = 1.0f;
                }
                if (split[1] < -1.0f)
                    split[1] = -1.0f;
            }
        }
        for (i = 0; i < 2; i++) {
            out[i] = 0.0f;
            if (locked[i] == 0) {
                float s = self->wheel[i].speed;
                split[i] = split[i] * (D_008438C0 * k / s);
                if (s < 0.0f)
                    split[i] = -split[i];
                if (cap < split[i])
                    split[i] = cap;
                else if (split[i] < -cap)
                    split[i] = -cap;
                out[i] = split[i] * s / k;
                if (s < 0.0f)
                    out[i] = -out[i];
            } else { if (w->m48C == out[i]) { split[i] = cap; out[i] = 0.0f; } }
        }
        cap = out[0];
        v = out[1];
        float total = (cap + v) * grip;
        if (0.0f < total) {
            total = func_00355F08(self, total) / total;
            out[0] = cap = out[0] * total;
            split[0] *= total;
            out[1] = v = out[1] * total;
            split[1] *= total;
        }
        float sum = 0.0f;
        if (sum < cap)
            sum = cap + sum;
        if (0.0f < v)
            sum = sum + v;
        w->m51C = sum / D_008438C0;
        if (w->m520 == 0) {
            split[0] = -split[0];
            split[1] = -split[1];
        }
        addTorque(&self->wheel[0], split[0]);
        addTorque(&self->wheel[1], split[1]);
        return;
    }

    float cap = D_008438D8 * D_008438D0;
    out[1] = v;
    float a = v;
    out[0] = a;
    float diff = func_00356300(self) * D_00843918 - race__readFloatAt0x658(self) * D_00843914;
    if (diff > 0.0f) {
        diff -= D_0084391C;
        if (!(diff < 0.0f)) {
            diff *= 0.5f;
            out[0] = a = a * (diff + 1.0f);
            out[1] = v = v * (1.0f - diff);
            if (a < -1.0f) {
                out[0] = -1.0f;
                out[1] = v = v - (a + 1.0f);
            }
            if (out[1] > 0.0f)
                out[1] = 0.0f;
        }
    } else if (diff < 0.0f) {
        diff += D_0084391C;
        if (!(diff > 0.0f)) {
            diff *= 0.5f;
            out[1] = v = v * (1.0f - diff);
            out[0] = a = a * (diff + 1.0f);
            if (v < -1.0f) {
                out[1] = -1.0f;
                out[0] = a = a - (v + 1.0f);
            }
            if (out[0] > 0.0f)
                out[0] = 0.0f;
        }
    }
    for (i = 0; i < 2; i++) {
        Wheel *wp = &self->wheel[i];
        float q = out[i];
        if (locked[i] == 0) {
            float s = wp->speed;
            q *= D_008438C0 * k / s;
            if (s < 0.0f)
                q = -q;
            if (q < -cap)
                q = -cap;
            else if (cap < q)
                q = cap;
        }
        if (w->m520 == 0)
            q = -q;
        wp->torque += q;
    }
}
