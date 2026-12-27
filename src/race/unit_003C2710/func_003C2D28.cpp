#include "types.h"
struct Obj { s32 v; };
static inline void ctor(Obj *const self, s32 n) { self->v = n; }
#include "spark_particle.h"
extern "C" void func_003C2B20(SparkParticleParam *) throw();

extern "C" void func_003C2D28(s32 init, s32 prio)
{
    if (prio == 0xFFFF && init == 1) func_003C2B20(&particle_param_);
}
