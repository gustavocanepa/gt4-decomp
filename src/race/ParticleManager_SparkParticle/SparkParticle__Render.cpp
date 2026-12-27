#include "spark_particle.h"

extern "C" void func_004A7AA8(Vec3 *, Vec3 *);
extern "C" void func_004A53F8(void);
extern "C" void func_004A7454(void);
extern "C" void func_004A5400(void);
extern "C" void ThickLine2(Vec3 *, Vec3 *, int, float);

void SparkParticle::Render()
{
    Vec3 v;
    func_004A7AA8(&v, &pos);
    if (flags & 1) {
        func_004A53F8();
        func_004A7454();
        ThickLine2(&lastDrawn, &v, SparkParticle__getColor(this), size);
        func_004A5400();
    } else {
        flags |= 1;
    }
    lastDrawn.x = v.x;
    lastDrawn.y = v.y;
    lastDrawn.z = v.z;
}
