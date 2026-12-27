/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Ground probe: asks the scene for the surface under (x, y, z) (func_00395910, which returns a plane and its id), then queries the hit
 * record (func_00395760). Returns 0 when the hit is flagged as invalid; otherwise stores the plane, its id, the hit's value at
 * +0x10 and the height at which the plane passes through (x, z), solved from nx*x + ny*y + nz*z + d = 0, and returns 1. */
#include "race/concourse_lighting.h"

extern "C" void func_00395760(CourseScene *, SurfaceHit *);
extern "C" void func_00395910(CourseScene *, f32 *, s32 *, f32 *);

extern "C" s32 func_00409A48(CourseScene *scene, SurfaceHit *hit, LightProbe *out, f32 x, f32 y, f32 z) {
    s32 planeId;
    f32 probePos[3];
    f32 *pl = out->plane;
    f32 t;
    probePos[0] = x;
    probePos[1] = y;
    probePos[2] = z;
    planeId = 0;
    func_00395910(scene, probePos, &planeId, pl);
    hit->id = planeId;
    hit->position.x = probePos[0];
    hit->position.y = probePos[1];
    t = 0.0f;
    hit->position.z = probePos[2];
    func_00395760(scene, hit);
    if (hit->missed != 0) {
        return 0;
    }
    if (pl[1] != 0.0f) {
        t = -(pl[0] * probePos[0] + pl[2] * probePos[2] + pl[3]) / pl[1];
    }
    out->height = t;
    out->id = planeId;
    out->surfaceHeight = hit->height;
    return 1;
}
