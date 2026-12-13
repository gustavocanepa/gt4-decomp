/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (duplicated arms (dy = ry - g); re-read of this->vx/vy/vz held in locals; ax/ay/az reused for the rebound). Rewritten naturally it is 180 of 186 instructions off. Not part of the build. */
struct ParticleParam {
    float drag;      /* 0x00 */
    float gravity;   /* 0x04 */
    float bounce;    /* 0x08 */
    float friction;  /* 0x0C */
    char pad10[0x34 - 0x10];
    float lifeScale; /* 0x34 */
    char pad38[0x88 - 0x38];
    float windStart; /* 0x88 */
    float windEnd;   /* 0x8C */
    float windRate;  /* 0x90 */
    float wind;      /* 0x94 */
};
extern ParticleParam particle_param_;
extern "C" float pglmRandom(void);

struct ParticleBase {
    int m0;
};
struct Particle : ParticleBase {
    virtual int getClassID();
    virtual int Update(float dt, bool init);
    virtual void Render();
    virtual void Init();
};
struct SparkParticle : Particle {
    unsigned short flags;
    short heat;
    float px, py, pz;
    float m18;
    float vx, vy, vz;
    float mass;
    float size;
    float nx, ny, nz, nd;
    float life;
    float lifeMax;
    int Update(float dt, bool init);
};

static inline float rsqrt_s(float a, float b)
{
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

int SparkParticle::Update(float dt, bool init)
{
    if (init)
        Init();
    float l = life - dt;
    life = l;
    if (l < 0.0f)
        return 0;
    ParticleParam *t = &particle_param_;
    float age = lifeMax - l;
    float vx = this->vx;
    float vy = this->vy;
    float vz = this->vz;
    float m = mass * dt;
    float k = -size * size * t->drag * m;
    px += vx * dt;
    py += vy * dt;
    pz += vz * dt;
    float dx = k * vx * vx;
    if (vx < 0.0f)
        dx = -dx;
    float g = t->gravity * dt;
    float ry = k * vy * vy;
    float dy;
    if (vy < 0.0f) {
        ry = -ry;
        dy = ry - g;
    } else
        dy = ry - g;
    float dz = k * vz * vz;
    if (vz < 0.0f)
        dz = -dz;
    if (t->windStart < age && age < t->windEnd) {
        if (pglmRandom() < t->windRate)
            dy += t->wind * (float)heat * (1.0f / 1024.0f) * m;
    }
    float nvx = this->vx + dx;
    float nvy = this->vy + dy;
    float nvz = this->vz + dz;
    this->vx = nvx;
    this->vy = nvy;
    this->vz = nvz;
    float dist = px * nx + py * ny + pz * nz + nd;
    if (dist < 0.0f) {
        float vn = nvx * nx + nvy * ny + nvz * nz;
        life *= t->lifeScale;
        px -= dist * nx;
        py -= dist * ny;
        pz -= dist * nz;
        /* a: the normal part of the velocity, then the rebound */
        float ax = vn * nx;
        float ay = vn * ny;
        float az = vn * nz;
        float tx = nvx - ax;
        float ty = nvy - ay;
        float tz = nvz - az;
        float e = t->bounce;
        float s = 1.0f - rsqrt_s((e + e) * t->friction * vn, tx * tx + ty * ty + tz * tz);
        ax = -e * nvx;
        ay = -e * nvy;
        az = -e * nvz;
        if (s < 0.0f) {
            this->vx = ax;
            this->vy = ay;
            this->vz = az;
        } else {
            tx *= s;
            ty *= s;
            tz *= s;
            this->vx = tx + ax;
            this->vy = ty + ay;
            this->vz = tz + az;
        }
    }
    return 1;
}
