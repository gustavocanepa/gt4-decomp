#ifndef GT4_RACE_LIGHT_SELECTION_H
#define GT4_RACE_LIGHT_SELECTION_H

/* Types shared by the two functions that pick the course lights nearest to a point: func_0038E7F8
 * (for a car model) and func_00409B68 (ConcourseLighting, used by the pit crew among others). Field and type names
 * are inferred, apart from ConcourseLighting. */

#include "types.h"
#include "course_scene.h"

struct Mat;
struct Light;

struct Vector3 { f32 x, y, z; };
struct Vector4 { f32 f[4]; };

/* Sets the four components of a vector or colour. That each vector was written as one group is inferred from
 * the code of both functions; the macro and its name are ours. Pass only arguments without side effects. */
#define SET_VECTOR4(vec, x, y, z, w) \
    do { \
        (vec).f[0] = (x); \
        (vec).f[1] = (y); \
        (vec).f[2] = (z); \
        (vec).f[3] = (w); \
    } while (0)

/* A light placed on the course. A range of 0 marks a directional light, whose position is its
 * direction and which is never attenuated. */
struct CourseLight {
    s32 type;               /* index into CourseLightTable::types */
    Vector3 axis;           /* axis of the spot cone */
    Vector3 position;
    f32 range;
};

/* Distance attenuation 1 / (k0 + k1 * d + k2 * d * d); the light is a spot unless angle is 180. */
struct LightFalloff { f32 angle, k0, k1, k2; };

struct CourseLightType {
    Vector4 color[3];       /* sent as light parameters 0, 1 and 4 by func_0038EFF8 */
    f32 pointSize;
    f32 unk34[2];
    f32 spotExponent;
    LightFalloff falloff;
    Vector4 color3;
    Vector4 pointColor;
    f32 unk70[4];
};

/* `types` has room for 19 entries between 0xE0 and groundColor. Nothing in the code that reads it checks
 * CourseLight::type against a limit, so how many entries the course data really uses is not known. */
struct CourseLightTable {
    char pad0[0x38];
    f32 colorScale;             /* colours are divided by it before they are sent */
    char pad3C[0x54 - 0x3C];
    f32 modelScale;
    char pad58[0xE0 - 0x58];
    CourseLightType types[19];  /* storage up to the next known field; see below */
    Vector4 groundColor;        /* 0xA60 */
    char padA70[0xA78 - 0xA70];
    f32 lightScale;
    char padA7C[0xEF0 - 0xA7C];
    Vector4 ambient;            /* 0xEF0 */
};

struct CourseData {
    char pad0[0x80];
    CourseLightTable *lightTable;
};

/* Identifies a part of the runway; it travels packed in one word. */
struct RunwayKey {
    u16 index;
    s16 section;
    RunwayKey() { index = -1; section = -1; }
    RunwayKey(s32 packed) { index = packed; section = packed >> 16; }
    s32 packed() const { return ((u32)section << 16) | index; }
};

struct Runway {
    char pad0[0x40];
    u16 lit;
    char pad42[0x50 - 0x42];
    u16 lightCount;
    char pad52[0x68 - 0x52];
    CourseLight *lights;
    bool hasLights() const { return lit != 0; }
};

/* A light under consideration: its weight, and the direction from the point to it. The direction is not set
 * for a directional light. The original leaves it unset too, and copies whole candidates as plain bytes when
 * it sorts them; only the code for lights with a range reads it. */
struct LightCandidate {
    CourseLight *light;
    f32 weight;
    f32 x, y, z;
};

/* One selected light: direction, then the four colours of its type. func_0038EFF8 sends the direction and
 * color[0] to color[2], func_0038F168 uses the direction and color[3], and ConcourseLighting__Unit__clear
 * clears all five vectors. */
struct LightUnit {
    Vector4 direction;
    Vector4 color[4];
};

/* A light to draw as a point (func_0038F5D0). */
struct LightPoint {
    Vector4 position;
    Vector4 color;
    f32 size;               /* square root of the weight */
    f32 typeSize;
};

/* The lights picked for a car model. */
struct ModelLights {
    LightUnit units[4];
    LightPoint points[6];
    s32 count;
    s32 pointCount;
    s32 selected;           /* 0: only lightA and lightB are valid */
    CourseLightTable *table;
    f32 lightA, lightB;
};

/* Where a model stands: a packed RunwayKey (negative: unknown) and the light values of the ground. */
struct GroundLight { s32 key; f32 b, a; };

class ModelNode {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Vector3 position(f32 time);                     /* +0x28 */
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15();
    virtual GroundLight groundLight();                      /* +0x88 */
};

typedef char CourseLightSizeCheck[sizeof(CourseLight) == 0x20 ? 1 : -1];
typedef char CourseLightTypeSizeCheck[sizeof(CourseLightType) == 0x80 ? 1 : -1];
typedef char LightCandidateSizeCheck[sizeof(LightCandidate) == 0x14 ? 1 : -1];
typedef char LightUnitSizeCheck[sizeof(LightUnit) == 0x50 ? 1 : -1];
typedef char LightPointSizeCheck[sizeof(LightPoint) == 0x28 ? 1 : -1];
typedef char ModelLightsCountCheck[(unsigned)&((ModelLights *)0)->count == 0x230 ? 1 : -1];
typedef char CourseLightTableColorCheck[(unsigned)&((CourseLightTable *)0)->groundColor == 0xA60 ? 1 : -1];
typedef char CourseLightTableAmbientCheck[(unsigned)&((CourseLightTable *)0)->ambient == 0xEF0 ? 1 : -1];

extern "C" void func_0038E7F8(ModelLights *self, CourseData *course, ModelNode *node, f32 time);
extern "C" void func_0038EFF8(ModelLights *self);             /* sends the lights to the renderer */
extern "C" void func_0038F168(ModelLights *self, s32 index);
extern "C" void func_0038F240(ModelLights *self);
/* Draws the point lights. The original caller passes whether the model is the camera's target as a fifth
 * argument, which the function never reads. */
extern "C" void func_0038F5D0(ModelLights *self, Mat *mat, void *buffer, Light *light, s32 focus);
extern "C" Runway *CourseData__getRunway(CourseData *data);
/* The light indices of a part of the runway, or null. */
extern "C" s16 *func_003E6C60(Runway *runway, RunwayKey *key);
extern "C" f32 func_004A5ED8(f32 degrees);          /* cosine */
extern "C" f32 func_0057D6C0(f32 base, f32 exponent); /* power */

static inline f32 rsqrt(f32 a, f32 b) {
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 maxf(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

#endif
