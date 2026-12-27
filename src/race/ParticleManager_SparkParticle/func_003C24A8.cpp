#include "spark_particle.h"
extern "C" float pglmRandom(void);
extern "C" float func_0057D1F0(float);
extern "C" float func_0057D2B8(float) throw();

static inline float root(float x) {
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline SparkParticle *next_particle(void *mgr) { return SparkParticle__structor_0(mgr); }
void func_003C24A8(void *mgr, Vec3 *pos, Vec3 *vel, Plane *ground, int count) {
    Vec3 v;
    int i = 0;
    float len = root(vel->x * vel->x + vel->z * vel->z);
    if (count > 0) {
        do {
            void *work = next_particle(mgr);
            SparkParticle *p = (SparkParticle *)work;
            if (!p)
                break;
            i++;
            work = &particle_param_;
            SparkParticleParam *t = (SparkParticleParam *)work;
            float a = (pglmRandom() - 0.5f) * 0x1.1df468p-6f * t->spread;
            float sp = pglmRandom() * (t->speedMax - t->speedMin) + t->speedMin;
            float s = func_0057D2B8(a) * sp;
            float c = func_0057D1F0(a) * sp;
            v.x = c * vel->x - s * vel->z;
            float r3 = pglmRandom();
            float r4 = pglmRandom();
            float q = (r3 + r4) * 0.5f;
            v.y = vel->y + (q - 0.5f) * len * t->lift;
            v.z = s * vel->x + c * vel->z;
            float sz = pglmRandom() * (t->sizeMax - t->sizeMin) + t->sizeMin;
            float m = sz * sz * sz * t->density;
            float w = pglmRandom() * (t->lifeMax - t->lifeMin) + t->lifeMin;
            func_003C1358(p, pos, &v, m, sz, ground, w, 0xFF229EFF);
        } while (i < count);
    }
}
