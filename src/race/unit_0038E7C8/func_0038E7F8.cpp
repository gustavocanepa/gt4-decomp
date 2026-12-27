/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Picks the course lights for a car model at the given time (called by the race render passes before
 * the model is drawn; func_0038EFF8 sends the result to the renderer).
 *
 * Asks the model which part of the runway it is on, or searches for the part under its position. If
 * the runway has lights enabled, weighs up to nine lights of that part by distance attenuation and
 * spot cone, sorts them by descending weight and copies the first four to `units`, with the colours
 * of attenuated lights scaled by the weight. Up to six attenuated lights are also listed as points,
 * which func_0038F5D0 draws. Otherwise only the two light values of the ground are kept.
 * Names are inferred. */
#include "race/light_selection.h"

/* All 0x30 bytes are written by GT4Course__RunwayData__checkHit, through the search. */
struct RunwayHit {
    Vector3 position;
    s32 type, flags;
    f32 lightA, lightB;
    f32 plane[4];
    RunwayKey key;          /* triangle and section */
};
typedef char RunwayHitSizeCheck[sizeof(RunwayHit) == 0x30 ? 1 : -1];

extern "C" s32 GT4Course__RunwayData__search(Runway *runway, RunwayHit *hit, const Vector3 *position);

static inline f32 sqrt(f32 a) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

extern "C" void func_0038E7F8(ModelLights *self, CourseData *course, ModelNode *node, f32 time) {
    CourseLightTable *table = course->lightTable;
    self->table = table;
    Runway *runway = CourseData__getRunway(course);
    self->count = 0;
    self->selected = 0;
    GroundLight ground = node->groundLight();
    if (ground.key < 0) {
        Vector3 position = node->position(time);
        RunwayHit hit;
        if (GT4Course__RunwayData__search(runway, &hit, &position) == 0)
            return;
        ground.key = hit.key.packed();
        ground.b = hit.lightB;
        ground.a = hit.lightA;
    }
    if (runway->hasLights()) {
        if (ground.key < 0)
            return;
        const Vector3 &position = node->position(time);
        s16 *list;
        {
            RunwayKey key(ground.key);
            list = func_003E6C60(runway, &key);
        }
        if (list == 0)
            return;
        s32 i = runway->lightCount;
        if (i >= 10)
            i = 9;
        LightCandidate found[9];
        s32 count = 0;
        for (; i > 0; i--, count++) {
            CourseLight *light = &runway->lights[*list++];
            s32 type = light->type;
            found[count].light = light;
            if (light->range == 0.0f) {
                found[count].weight = 1.0f;
            } else {
                f32 dx = light->position.x - position.x;
                f32 dy = light->position.y - position.y;
                f32 dz = light->position.z - position.z;
                f32 squared = dx * dx + dy * dy + dz * dz;
                f32 inverse = rsqrt(1.0f, squared);
                dz *= inverse;
                dx *= inverse;
                dy *= inverse;
                f32 weight = 1.0f / (table->types[type].falloff.k0 + table->types[type].falloff.k1 * (squared * inverse)
                                     + table->types[type].falloff.k2 * squared);
                if (table->types[type].falloff.angle != 180.0f) {
                    f32 limit = func_004A5ED8(table->types[type].falloff.angle);
                    f32 cosine = maxf(0.0f, dx * light->axis.x + dy * light->axis.y + dz * light->axis.z);
                    if (limit <= cosine)
                        weight *= func_0057D6C0(cosine, table->types[type].spotExponent);
                    else
                        weight = 0.0f;
                }
                found[count].weight = weight;
                found[count].x = dx;
                found[count].y = dy;
                found[count].z = dz;
            }
        }
        for (i = count - 1; i > 0; i--) {
            for (s32 j = 0; j < i; j++) {
                if (found[j].weight < found[j + 1].weight) {
                    LightCandidate swapped = found[j];
                    found[j] = found[j + 1];
                    found[j + 1] = swapped;
                }
            }
        }
        self->count = count < 5 ? count : 4;
        for (i = 0; i < self->count; i++) {
            CourseLight *light = found[i].light;
            s32 type = light->type;
            if (light->range == 0.0f) {
                SET_VECTOR4(self->units[i].direction, light->position.x, light->position.y, light->position.z, 0.0f);
                SET_VECTOR4(self->units[i].color[0], table->types[type].color[0].f[0], table->types[type].color[0].f[1],
                            table->types[type].color[0].f[2], table->types[type].color[0].f[3]);
                SET_VECTOR4(self->units[i].color[1], table->types[type].color[1].f[0], table->types[type].color[1].f[1],
                            table->types[type].color[1].f[2], table->types[type].color[1].f[3]);
                SET_VECTOR4(self->units[i].color[2], table->types[type].color[2].f[0], table->types[type].color[2].f[1],
                            table->types[type].color[2].f[2], table->types[type].color[2].f[3]);
                SET_VECTOR4(self->units[i].color[3], table->types[type].color3.f[0], table->types[type].color3.f[1],
                            table->types[type].color3.f[2], table->types[type].color3.f[3]);
            } else {
                f32 x = found[i].x, y = found[i].y, z = found[i].z, weight = found[i].weight;
                SET_VECTOR4(self->units[i].direction, x, y, z, 0.0f);
                SET_VECTOR4(self->units[i].color[0], table->types[type].color[0].f[0] * weight, table->types[type].color[0].f[1] * weight,
                            table->types[type].color[0].f[2] * weight, table->types[type].color[0].f[3] * weight);
                SET_VECTOR4(self->units[i].color[1], table->types[type].color[1].f[0] * weight, table->types[type].color[1].f[1] * weight,
                            table->types[type].color[1].f[2] * weight, table->types[type].color[1].f[3] * weight);
                SET_VECTOR4(self->units[i].color[2], table->types[type].color[2].f[0] * weight, table->types[type].color[2].f[1] * weight,
                            table->types[type].color[2].f[2] * weight, table->types[type].color[2].f[3] * weight);
                SET_VECTOR4(self->units[i].color[3], table->types[type].color3.f[0], table->types[type].color3.f[1],
                            table->types[type].color3.f[2], table->types[type].color3.f[3] * weight);
            }
        }
        self->pointCount = 0;
        for (i = 0; i < count && self->pointCount < 6; i++) {
            CourseLight *light = found[i].light;
            s32 type = light->type;
            if (light->range != 0.0f) {
                self->points[self->pointCount].size = sqrt(found[i].weight);
                self->points[self->pointCount].typeSize = table->types[type].pointSize;
                self->points[self->pointCount].position.f[0] = light->position.x;
                self->points[self->pointCount].position.f[1] = light->position.y;
                self->points[self->pointCount].position.f[2] = light->position.z;
                self->points[self->pointCount].position.f[3] = 1.0f;
                SET_VECTOR4(self->points[self->pointCount].color, table->types[type].pointColor.f[0],
                            table->types[type].pointColor.f[1], table->types[type].pointColor.f[2],
                            table->types[type].pointColor.f[3]);
                self->pointCount++;
            }
        }
        self->selected = 1;
    } else {
        f32 b = ground.b, a = ground.a;
        self->count = 1;
        self->lightA = a;
        self->lightB = b;
        self->selected = 0;
    }
}
