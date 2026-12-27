/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "spark_particle.h"
static inline void set(SparkColorKey *p, float r,float g,float b,float a,float time) { p->r=r; p->g=g; p->b=b; p->a=a; p->time=time; }
extern "C" void func_003C2B20(SparkParticleParam *p) {
 p->drag = 0x1.6666220000000p-2f;
 p->gravity = 0x1.39eb840000000p+3f;
 p->bounce = 0x1.ffff780000000p-2f;
 p->friction = 0x1.ffff780000000p-2f;
 p->spread = 0x1.4000000000000p+3f;
 p->speedMin = 0x1.3332ac0000000p-2f;
 p->speedMax = 0x1.6666220000000p-1f;
 p->lift = 0x1.9999120000000p-3f;
 p->sizeMin = 0x1.479d4c0000000p-7f;
 p->sizeMax = 0x1.47a5b00000000p-6f;
 p->density = 0x1.2c00000000000p+8f;
 p->lifeMin = 0x1.3333100000000p-1f;
 p->lifeMax = 0x1.ffffcc0000000p+0f;
 p->lifeScale = 0x1.3333100000000p-1f;
 p->gustStart = 0x1.70a1be0000000p-4f;
 p->gustEnd = 0x1.c28e4e0000000p-4f;
 p->gustRate = 0x1.ccccaa0000000p-1f;
 p->gust = 0x1.1686540000000p-7f;
 p->radius = 0x1.9000000000000p+6f;
 p->countMin=5; p->countMax=20; p->countScale=200.0f; p->always=0;
 set(&p->colors[0],1.0f,0x1.333310p-1f,0x1.999912p-3f,1.0f,0x1.999998p-1f);
 set(&p->colors[1],0x1.ffffbcp-1f,0x1.ffff78p-2f,0.0f,1.0f,0x1.999912p-2f);
 set(&p->colors[2],0x1.999956p-1f,0.0f,0.0f,1.0f,0x1.333226p-3f);
 set(&p->colors[3],0x1.999912p-3f,0.0f,0.0f,1.0f,0.0f);
}
