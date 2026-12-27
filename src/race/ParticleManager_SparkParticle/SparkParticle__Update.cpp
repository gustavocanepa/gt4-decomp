/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spark_particle.h"

extern "C" float pglmRandom(void);

/* a / sqrt(b) */
static inline float rsqrt_s(float a, float b)
{
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Ages the particle, applies drag, gravity and a random gust to its velocity, moves it, and bounces
 * it off its ground plane with friction. Returns 0 once its life runs out, otherwise 1. */
int SparkParticle::Update(float dt, bool init)
{
    if (init)
        Init();
    float l = life - dt;
    life = l;
    if (l < 0.0f)
        return 0;
    SparkParticleParam *t = &particle_param_;
    float age = lifeStart - l;
    float m = inverseMass * dt;
    float k = -size * size * t->drag * m;
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
    pos.z += vel.z * dt;
    float rx = k * vel.x * vel.x;
    float dx = vel.x < 0.0f ? -rx : rx;
    float g = t->gravity * dt;
    float ry = k * vel.y * vel.y;
    float dy = (vel.y < 0.0f ? -ry : ry) - g;
    float rz = k * vel.z * vel.z;
    float dz = vel.z < 0.0f ? -rz : rz;
    if (t->gustStart < age && age < t->gustEnd) {
        if (pglmRandom() < t->gustRate)
            dy += t->gust * (float)speed * (1.0f / 1024.0f) * m;
    }
    float vx = vel.x + dx;
    float vy = vel.y + dy;
    float vz = vel.z + dz;
    vel.x = vx;
    vel.y = vy;
    vel.z = vz;
    float dist = pos.x * ground.a + pos.y * ground.b + pos.z * ground.c + ground.d;
    if (dist < 0.0f) {
        float vn = vx * ground.a + vy * ground.b + vz * ground.c;
        life *= t->lifeScale;
        pos.x -= dist * ground.a;
        pos.y -= dist * ground.b;
        pos.z -= dist * ground.c;
        /* The part of the velocity along the normal; tx, ty and tz are the part along the ground. */
        float ax = vn * ground.a;
        float ay = vn * ground.b;
        float az = vn * ground.c;
        float tx = vx - ax;
        float ty = vy - ay;
        float tz = vz - az;
        float e = t->bounce;
        float s = 1.0f - rsqrt_s((e + e) * t->friction * vn, tx * tx + ty * ty + tz * tz);
        /* The rebound. */
        ax = -e * vx;
        ay = -e * vy;
        az = -e * vz;
        if (s < 0.0f) {
            vel.x = ax;
            vel.y = ay;
            vel.z = az;
        } else {
            tx *= s;
            ty *= s;
            tz *= s;
            vel.x = tx + ax;
            vel.y = ty + ay;
            vel.z = tz + az;
        }
    }
    return 1;
}
