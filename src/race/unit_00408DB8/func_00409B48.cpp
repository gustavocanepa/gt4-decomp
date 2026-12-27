#include "race/concourse_lighting.h"

/* Ground probe for callers that do not need the surface record. */
extern "C" s32 func_00409B48(CourseScene *scene, LightProbe *probe, f32 x, f32 y, f32 z) {
    SurfaceHit hit;
    return func_00409A48(scene, &hit, probe, x, y, z);
}
