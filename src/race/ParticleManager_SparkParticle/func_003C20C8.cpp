#include "spark_particle.h"

void func_003C20C8(void *owner, Vec3 *pos, Vec3 *vel, float mass, float size,
                   Plane *ground, float life, unsigned int color)
{
    SparkParticle *p = SparkParticle__structor_0(owner);
    if (p)
        func_003C1358(p, pos, vel, mass, size, ground, life, color);
}
