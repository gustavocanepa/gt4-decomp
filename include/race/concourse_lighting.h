#ifndef GT4_RACE_CONCOURSE_LIGHTING_H
#define GT4_RACE_CONCOURSE_LIGHTING_H

/* ConcourseLighting (GT HD name) and the ground probe it starts from. Field names are inferred. */

#include "race/light_selection.h"

/* Ground probe result. */
struct LightProbe {
    f32 height;             /* of the plane at the probed x and z */
    f32 surfaceHeight;      /* SurfaceHit::height; func_003CCC28 places a crew member with it */
    f32 plane[4];
    s32 id;                 /* packed RunwayKey */
    void clear() {
        height = 0.0f;
        surfaceHeight = 0.0f;
        id = 0;
        plane[3] = 0.0f;
        plane[2] = 0.0f;
        plane[1] = 0.0f;
        plane[0] = 0.0f;
    }
};

/* Course surface query record (func_00395760). */
struct SurfaceHit {
    Vector3 position;
    s32 id;
    f32 height;
    f32 lightA, lightB;
    char pad1C[0x30 - 0x1C];
    u8 missed;
    char pad31[0x40 - 0x31];
};

struct ConcourseLighting {
    f32 lightA, lightB;
    s32 count;
    LightUnit units[4];
};

typedef char LightProbeSizeCheck[sizeof(LightProbe) == 0x1C ? 1 : -1];
typedef char SurfaceHitSizeCheck[sizeof(SurfaceHit) == 0x40 ? 1 : -1];
typedef char ConcourseLightingSizeCheck[sizeof(ConcourseLighting) == 0x14C ? 1 : -1];

/* All three return 0 when there is no ground under the point. The order of the floats among the other
 * parameters does not show in the registers; this one matches in the definitions and every caller. */
extern "C" s32 func_00409A48(CourseScene *scene, SurfaceHit *hit, LightProbe *probe, f32 x, f32 y, f32 z);
extern "C" s32 func_00409B48(CourseScene *scene, LightProbe *probe, f32 x, f32 y, f32 z);
extern "C" s32 func_00409B68(ConcourseLighting *self, f32 x, f32 y, f32 z, CourseScene *scene, LightProbe *probe);

#endif
