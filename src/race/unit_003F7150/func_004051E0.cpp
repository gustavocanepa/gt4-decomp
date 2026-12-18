union I { int i; float f; };
struct W { I a0; char p[4]; I a8; char p1[0xa8]; float b4; char p2[0xc]; float c4; char p3[0x48]; float k; };
extern "C" float *race__readWordAt0x0Plus0x10_00385B18(int);
extern "C" float *race__readWordAt0x0Plus0x10_003861F8(int);
extern "C" float *race__readWordAt0x0Plus0x60_00386338(int);
extern "C" float *DRIVERSUPPORT_NAME__GetMotoristDynamicParameter(void);
extern "C" float engine__readFloatAt0x14(float *);
union P { float *p; int i; };
struct St { float acc; P vel; P pos; };

extern "C" void func_004051E0(W *w)
{
    St s;
    float z = 0.0f;
    float *b4 = &w->b4;
    float *vel = race__readWordAt0x0Plus0x10_003861F8(w->a8.i);
    float *pos = race__readWordAt0x0Plus0x60_00386338(w->a8.i);
    s.vel.p = vel;
    s.pos.p = pos;
    s.acc = z;
    float *g = race__readWordAt0x0Plus0x10_00385B18(w->a0.i);
    float r = *g / engine__readFloatAt0x14(DRIVERSUPPORT_NAME__GetMotoristDynamicParameter());
    s.acc = s.acc + ((1.0f - r) * -0x1.399998p+3f - r * 0x1.87fffep+5f);
    s.acc = s.acc - *s.vel.p * z;
    float k = w->k;
    *s.vel.p += s.acc * k;
    *s.pos.p += *s.vel.p * k;
    s.acc = z;
    if (*race__readWordAt0x0Plus0x60_00386338(w->a8.i) <= *b4) {
        *race__readWordAt0x0Plus0x60_00386338(w->a8.i) = *b4;
        *race__readWordAt0x0Plus0x10_003861F8(w->a8.i) = w->c4;
    } else {
        float *p = race__readWordAt0x0Plus0x60_00386338(w->a8.i);
        if (*b4 + engine__readFloatAt0x14(DRIVERSUPPORT_NAME__GetMotoristDynamicParameter()) < *p) {
            float *q = race__readWordAt0x0Plus0x60_00386338(w->a8.i);
            *q = *b4 + engine__readFloatAt0x14(DRIVERSUPPORT_NAME__GetMotoristDynamicParameter());
        }
    }
    float *t = race__readWordAt0x0Plus0x10_00385B18(w->a0.i);
    *t = *race__readWordAt0x0Plus0x60_00386338(w->a8.i) - *b4;
}
