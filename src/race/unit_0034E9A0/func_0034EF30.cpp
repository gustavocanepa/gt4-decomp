/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Builds the engine's torque table from the tuning parameters: rpm grid, rev limit, torque per
   rpm point scaled between the low and top factors, the power figure and the turbo boost.
   Shapes that decide the code: speeds is taken after the first loop (gcse PRE then puts e+0xC on
   the loop-skip edge, which leaves the loop-exit jump whose delay-slot steal adds the label that
   keeps the reloads of p->low/top below), the == 0 ... else scale forms (ifcvt case 1), and
   if (c < -1) c += 0x10000 (jump.c store-flag add: slt + mult by a hoisted 0x10000). */
struct Params {
    char pad0[7];
    unsigned char boost;         /* 0x07 */
    char pad1[0xBA - 0x08];
    unsigned short power;        /* 0xBA */
    unsigned char idle;          /* 0xBC */
    unsigned char limit;         /* 0xBD */
    unsigned char rev_min;       /* 0xBE */
    unsigned char count;         /* 0xBF */
    unsigned char rpm[24];       /* 0xC0 */
    short corr[24];              /* 0xD8 */
    unsigned short high;         /* 0x108 */
    unsigned short top;          /* 0x10A */
    unsigned char low;           /* 0x10C */
};

struct Engine {
    short count;                 /* 0x00 */
    char pad02[0xC - 2];
    float speeds[24];            /* 0x0C */
    float torque[24];            /* 0x6C */
    unsigned short rev_limit;    /* 0xCC */
    short idle;                  /* 0xCE */
    float power;                 /* 0xD0 */
    char pad_d4[0xDB - 0xD4];
    unsigned char turbo;         /* 0xDB */
    float boost;                 /* 0xDC */
    float ratio;                 /* 0xE0 */
};

struct Config { unsigned char pad[8]; unsigned char ratio; unsigned char pad9[0x13C - 9]; unsigned char flat; };
extern Config D_00620CD8;

extern "C" int func_00359A38(Engine *, int, float *, float *, int, int) throw();
extern "C" void func_0034ED48(Params *, Engine *, int) throw();
extern "C" float func_0034ECF0(Engine *, short, short, float *) throw();
extern "C" float func_0034EC30(Engine *, short, short, float *) throw();

extern "C" void func_0034EF30(Engine *e, Params *p, int turbo, int arg)
{
    float tmp[2];
    int i;
    int n;

    e->idle = p->idle * 10;
    if (p->limit != 0) {
        e->rev_limit = p->limit * 100;
    } else {
        e->rev_limit = p->rpm[p->count - 1] * 100;
    }
    int min = p->rev_min * 100 + 200;
    if (e->rev_limit < min)
        e->rev_limit = min;
    n = p->count;
    if (p->corr[n - 1] == 0)
        p->corr[n - 1] = p->corr[n - 2];

    n = p->count;
    for (i = 0; i < n; i++)
        e->speeds[i] = (float)(p->rpm[i] * 100) * 0x1.acee9cp-4f;

    float *speeds = e->speeds;
    float low;
    if (p->low == 0)
        low = 1.0f;
    else
        low = p->low * 0x1.47ae14p-7f;
    float top;
    if (p->top == 0)
        top = 1.0f;
    else
        top = p->top * 0x1.0624dcp-10f;
    float first = e->speeds[0];
    float last = e->speeds[n - 1];
    float high;
    if (p->high == 0)
        high = 1.0f;
    else
        high = p->high * 0x1.0624dcp-10f;
    high = high * 0x1.47ae14p-7f;
    int boost = p->boost;
    if (boost != 0 && boost != 100)
        high = high * (boost / 100.0f);

    for (i = 0; i < n; i++) {
        int c = p->corr[i];
        if (c < -1)
            c += 0x10000;
        e->torque[i] = (float)c * 0x1.399998p+3f * (high * (low + (top - low) * (speeds[i] - first) / (last - first)));
    }
    func_00359A38(e, p->count, speeds, e->torque, 0, 0);

    float power = p->power * 0x1.999998p-4f * 0x1.399998p+3f;
    float top_speed = e->speeds[p->count - 1];
    if (D_00620CD8.flat != 0)
        e->power = power * 0x1.ccccccp-1f;
    else
        e->power = power / top_speed;

    func_0034ED48(p, e, arg);
    for (i = 0; i < e->count; i++) {
        short rpm = p->rpm[i] * 100;
        float a = func_0034ECF0(e, rpm, rpm, tmp);
        e->torque[i] *= a / func_0034EC30(e, rpm, rpm, tmp);
    }
    e->turbo = 0;
    e->boost = 0.0f;
    if (turbo > 0) {
        e->turbo = 1;
        float b = (float)turbo * 0x1.399998p+3f * 0x1.661998p+9f * 0x1.921fb4p+2f / 60.0f;
        float ratio = D_00620CD8.ratio * 0x1.47ae14p-7f;
        e->ratio = ratio;
        e->boost = b / (1.0f - ratio * 0.5f);
    }
}
