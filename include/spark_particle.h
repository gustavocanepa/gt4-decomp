#ifndef GT4_SPARK_PARTICLE_H
#define GT4_SPARK_PARTICLE_H

/* The spark particle class and its settings. Class and method names come from GT HD
 * (config/gthd_names.txt); field names are inferred from how the functions use them. */

struct Vec3 { float x, y, z; };

/* a * x + b * y + c * z + d = 0 */
struct Plane { float a, b, c, d; };

struct Particle {
    Particle *next;
    virtual int getClassID();
    virtual int Update(float dt, bool init);
    virtual void Render();
    virtual void Init();
    /* two more slots follow: write and read */
};

struct SparkParticle : Particle {
    unsigned short flags;   /* 0x08: 1 once drawn, so lastDrawn is valid */
    short speed;            /* 0x0A: at the start, times 1024 */
    Vec3 pos;               /* 0x0C */
    float unk18;
    Vec3 vel;               /* 0x1C */
    float inverseMass;      /* 0x28 */
    float size;             /* 0x2C */
    Plane ground;           /* 0x30 */
    float life;             /* 0x40: time left */
    float lifeStart;        /* 0x44 */
    unsigned int color;     /* 0x48: ABGR */
    Vec3 lastDrawn;         /* 0x4C */

    virtual int getClassID();
    virtual int Update(float dt, bool init);
    virtual void Render();
    virtual void Init();
};
typedef char SparkParticleSizeCheck[sizeof(SparkParticle) == 0x58 ? 1 : -1];

struct SparkColorKey {
    float r, g, b, a;
    float time;
};

/* The settings func_003C2B20 fills in. */
struct SparkParticleParam {
    float drag;             /* 0x00 */
    float gravity;          /* 0x04 */
    float bounce;           /* 0x08 */
    float friction;         /* 0x0C */
    float spread;           /* 0x10: degrees */
    float speedMin;         /* 0x14 */
    float speedMax;         /* 0x18 */
    float lift;             /* 0x1C */
    float sizeMin;          /* 0x20 */
    float sizeMax;          /* 0x24 */
    float density;          /* 0x28 */
    float lifeMin;          /* 0x2C */
    float lifeMax;          /* 0x30 */
    float lifeScale;        /* 0x34: applied at each bounce */
    SparkColorKey colors[4]; /* 0x38 */
    float gustStart;        /* 0x88: particle age */
    float gustEnd;          /* 0x8C */
    float gustRate;         /* 0x90: chance per update */
    float gust;             /* 0x94 */
    float radius;           /* 0x98 */
    int countMin;           /* 0x9C */
    int countMax;           /* 0xA0 */
    float countScale;       /* 0xA4 */
    int always;             /* 0xA8 */
};
typedef char SparkParticleParamSizeCheck[sizeof(SparkParticleParam) == 0xAC ? 1 : -1];

extern SparkParticleParam particle_param_;

extern "C" {
/* The ABGR colour for the time left. */
unsigned int SparkParticle__getColor(SparkParticle *particle);
/* A new particle in the owner's list, or 0. */
SparkParticle *SparkParticle__structor_0(void *owner);
/* Sets a particle up. */
void func_003C1358(SparkParticle *particle, Vec3 *pos, Vec3 *vel, float mass, float size,
                   Plane *ground, float life, unsigned int color) throw();
/* Adds one particle with the given values. */
void func_003C20C8(void *owner, Vec3 *pos, Vec3 *vel, float mass, float size,
                   Plane *ground, float life, unsigned int color);
/* Adds up to count particles with random values around the given velocity. */
void func_003C24A8(void *owner, Vec3 *pos, Vec3 *vel, Plane *ground, int count);
}

#endif
