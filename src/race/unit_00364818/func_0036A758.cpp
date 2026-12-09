/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Per-frame update of a car-group controller: four loops over the cars (0xEC bytes each at self+0x164) and their
 * 0x34-byte vectors (self+0x7B8) using the link/wheel table returned by func_00359510. The loops reset and refresh
 * each car's state flag and vector, apply func_00369DE8 per link with parameters from the 0x58-byte Prm rows at
 * data+0x308 (func_0036A048 for paired cars), and build a per-car sum scaled by the settings in D_00620CD8. The
 * isLeft/isRight/getLidx helpers use an early-return form and the side tests are written (side ^ 1) == 0, both to
 * reproduce the original's compares; field names are placeholders. */
typedef unsigned char u8;

struct Info {
    u8 type;
    u8 n;
    u8 n2;
    char pad3;
    u8 cnt[8];
    u8 pa[4];
    u8 lidx[4];
    u8 idx[8];
    u8 side[8];
    u8 other[8];
    u8 wheel[8];
    char pad34[8];
    signed char lr[8];
};
struct Prm { char pad0[0xC]; float fC; float f10; char pad14[0x3C - 0x14]; float f3C; char pad40[0x58 - 0x40]; };
struct Data {
    char pad0[0x10];
    float a10[6];
    float a28[3];
    float f34;
    float f38;
    char pad3C[0x2C4 - 0x3C];
    float a2C4[1];
    char pad2C8[0x308 - 0x2C8];
    Prm prm[8];
    char pad[0x1004 - 0x308 - 8 * 0x58];
    float f1004;
    char pad1008[0x1060 - 0x1008];
    float f1060;
};
struct Car {
    char pad0[4];
    float f4;
    float f8;
    char padC[0x48 - 0xC];
    float f48;
    char pad4C[0x94 - 0x4C];
    float f94;
    char pad98[0x9C - 0x98];
    float f9C;
    char padA0[0xD4 - 0xA0];
    float fD4;
    float fD8;
    u8 cDC;
    char padDD[0xEC - 0xDD];
};
struct Vec { char pad0[0x1C]; float x, y, z; char pad28[0x34 - 0x28]; };
struct S {
    char pad0[0x24];
    float f24, f28, f2C;
    char pad30[0x410 - 0x30];
    float in[4];
    float out[4];
    char pad430[0x468 - 0x430];
    float f468;
    char pad46C[0x4D4 - 0x46C];
    float f4D4;
    char pad4D8[0x544 - 0x4D8];
    float f544, f548, f54C;
    char pad550[0x554 - 0x550];
    float f554;
    char pad558[0x564 - 0x558];
    float f564;
    char pad568[0x56C - 0x568];
    float f56C;
    char pad570[0x578 - 0x570];
    float f578;
    char pad57C[0x580 - 0x57C];
    float f580, f584;
    char pad588[0x5A8 - 0x588];
    float f5A8, f5AC;
    char pad5B0[0x5B8 - 0x5B0];
    float f5B8;
};
struct Self {
    char pad0[0x10];
    Data *data;
    char pad14[0x164 - 0x14];
    Car cars[4];
    char pad514[0x7B8 - 0x514];
    Vec vecs[4];
};
struct Settings { char pad0[0x139]; u8 f139; };
extern Settings D_00620CD8;
extern "C" u8 D_00620E11;

#define CAR(self, i) (&(self)->cars[i])
#define VEC(self, i) (&(self)->vecs[i])

extern "C" Info *func_00359510(Data *);
extern "C" float func_0035D248(Self *, int);
extern "C" void func_00369DE8(Self *, Car *, float, Prm *, float, int, int);
extern "C" float func_0036A048(Car *, Car *, Prm *);
extern "C" float func_0036A578(Data *, int, float, float);
extern "C" float func_0036A690(Data *, int, float, float);
extern "C" float func_0057D1F0(float);

static inline bool isLeft(Info *info, int i)
{
    if (i >= info->n) return false;
    return info->lr[i] > 0;
}
static inline bool isRight(Info *info, int i)
{
    if (i >= info->n) return false;
    return info->lr[i] < 0;
}
static inline u8 getIdx(Info *info, int i)
{
    u8 r = 0;
    if (i < info->n) r = info->idx[i];
    return r;
}
static inline u8 getIdx2(Info *info, int i)
{
    u8 r = 0;
    if (i >= info->n)
        return r;
    r = info->idx[i];
    return r;
}
static inline u8 getLidx(Info *info, int i)
{
    if (i >= info->n2) return 0;
    return info->lidx[i];
}

extern "C" void func_0036A758(Self *self)
{
    S *s = (S *)((char *)self + 0x104);
    int i;
    Data *data = self->data;
    Info *info = func_00359510(data);
    float link[4];

    i = 0;
    if (i < info->n) {
    Vec *v = self->vecs;
    Car *c = self->cars;
    do {
        int w = info->wheel[i];
        float a = data->a28[w] * s->f584;
        float b = data->a10[w] * s->f580;
        float t = 0.0f;
        if (info->side[i] == 0)
            t += a;
        else if ((info->side[i] ^ 1) == 0)
            t -= a;
        if (isLeft(info, i))
            t += b;
        else if (isRight(info, i))
            t -= b;
        c->fD8 = (s->f544 + s->f24 * t) * v->x + (s->f548 + s->f28 * t) * -v->z + (s->f54C + s->f2C * t) * v->y;
        i++;
        c++;
        v++;
    } while (i < info->n);
    }

    for (i = 0; i < info->n; i++) {
        u8 k = getIdx(info, i);
        Car *c = CAR(self, i);
        float x = s->in[i];
        Prm *p = &data->prm[k];
        int st;
        if (c->f48 > 0.0f)
            st = 1;
        else
            st = 0;
        func_00369DE8(self, c, x, p, func_0035D248(self, i), i, k);
        if (st == 0 && c->f48 > 0.0f)
            st = 2;
        else if (st == 1 && c->f48 == 0.0f)
            st = 3;
        c->cDC = st;
        float d = c->f94 - p->f10;
        c->f8 = func_0036A690(data, i, s->f468, d);
        if (info->type != 1)
            c->f4 = func_0036A578(data, i, s->f468, d);
        else
        {
            float g = data->f1004;
            c->f4 = s->f468 * (g * func_0057D1F0(s->f56C - s->f578));
        }
    }

    for (i = 0; i < info->n2; i++) {
        link[i] = 0.0f;
        int a = info->pa[i];
        int b = info->other[a];
        if (b != 0x7F) {
            Car *ca = &self->cars[a];
            Car *cb = &self->cars[b];
            Prm *p = &data->prm[getLidx(info, i)];
            link[i] = func_0036A048(ca, cb, p);
        }
    }

    float f7 = 0.0f;
    if (D_00620E11 == 0)
        f7 = data->f34 * -s->f554;
    s->f5B8 = 0.0f;
    if (info->type == 1)
        s->f5B8 = s->f554 * s->f4D4 * s->f2C;
    float a564 = s->f564;
    float f6 = data->f38 * a564;

    for (i = 0; i < info->n; i++) {
        Car *c = CAR(self, i);
        float f = c->f9C;
        if (c->f48 == 0.0f)
            f = -data->prm[getIdx(info, i)].f3C;
        if (info->other[i] != 0x7F) {
            float l = link[info->wheel[i]];
            if (info->side[i] == 0)
                f -= l;
            else if ((info->side[i] ^ 1) == 0)
                f += l;
        }
        float g = f6;
        if (isLeft(info, i)) {
            int cnt = info->cnt[0];
            float fc = (float)cnt;
            f -= s->f5A8 / fc;
            if (cnt != 2)
                g = f6 * (2.0f / fc);
            f += g;
        } else if (isRight(info, i)) {
            int cnt = info->cnt[1];
            float fc = (float)cnt;
            f -= s->f5AC / fc;
            if (cnt != 2)
                g = f6 * (2.0f / fc);
            f -= g;
        }
        if (info->other[i] != 0x7F) {
            if (D_00620CD8.f139) {
                u8 k = getIdx2(info, i);
                float v = (s->in[i] - data->prm[k].fC) + data->a2C4[k];
                v = (data->f1060 + v) / data->a28[k];
                v *= c->fD4;
                if (info->side[i] == 0)
                    f -= v;
                else if ((info->side[i] ^ 1) == 0)
                    f += v;
            } else {
                if (info->side[i] == 0)
                    f += f7;
                else if ((info->side[i] ^ 1) == 0)
                    f -= f7;
            }
        }
        s->out[i] = f;
    }
}
