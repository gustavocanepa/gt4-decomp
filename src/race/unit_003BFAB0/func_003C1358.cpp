/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spark_particle.h"

static inline float root(float x) {
    float result;
    __asm__("sqrt.s %0, %1" : "=f"(result) : "f"(x));
    return result;
}

void func_003C1358(SparkParticle *p, Vec3 *pos, Vec3 *vel, float mass, float size,
                   Plane *ground, float life, unsigned int color) throw()
{
    p->flags = 0;
    p->pos.x = pos->x;
    p->pos.y = pos->y;
    p->pos.z = pos->z;
    p->unk18 = 1.0f;
    p->vel.x = vel->x;
    p->vel.y = vel->y;
    p->vel.z = vel->z;
    p->inverseMass = 1.0f / mass;
    p->size = size;
    p->ground.a = ground->a;
    p->ground.b = ground->b;
    p->ground.c = ground->c;
    p->ground.d = ground->d;
    p->life = life;
    p->lifeStart = life;
    p->color = color;
    float x = vel->x, y = vel->y, z = vel->z;
    int speed = (int)(root(x*x + y*y + z*z) * 1024.0f);
    if (speed <= 0x7FFF) {
        p->speed = speed;
        return;
    }
    p->speed = 0x7FFF;
}
