union I { int i; float f; };
struct W { I a0; char p[4]; I a8; char p1[0xc]; I a18; char p2[0xf4]; float k; };
extern "C" float race__readFloatAt0x590(int);
extern "C" float *race__readWordAt0x0Plus0x18_00385B38(int);
extern "C" float *race__readWordAt0x0Plus0x18_00386218(int);
union P { float *p; int i; };
struct St { float acc; P vel; P pos; };

static inline void fix(St *s, float a, float v, float p) { s->acc = a; *s->vel.p = v; *s->pos.p = p; }

static inline void clampp(St *s, float zero)
{
    float p = *s->pos.p;
    if (p > 1.0f) fix(s, zero, zero, 1.0f);
    else if (p < zero) fix(s, zero, zero, zero);
}

extern "C" void func_00405668(W *w)
{
    St s;
    float z = 0.0f;
    float target = race__readFloatAt0x590(w->a18.i);
    float *vel = race__readWordAt0x0Plus0x18_00386218(w->a8.i);
    float *pos = race__readWordAt0x0Plus0x18_00385B38(w->a0.i);
    s.vel.p = vel;
    s.pos.p = pos;
    s.acc = z;
    s.acc = (target - *pos) * 30.0f + s.acc;
    s.acc = s.acc - *vel * 5.0f;
    float k = w->k;
    *vel += s.acc * k;
    *pos += *vel * k;
    s.acc = z;
    if ((*race__readWordAt0x0Plus0x18_00386218(w->a8.i) > z && target < *race__readWordAt0x0Plus0x18_00385B38(w->a0.i)) ||
        (*race__readWordAt0x0Plus0x18_00386218(w->a8.i) < z && *race__readWordAt0x0Plus0x18_00385B38(w->a0.i) < target)) {
        fix(&s, 0.0f, 0.0f, target);
    }
    clampp(&s, 0.0f);
}
