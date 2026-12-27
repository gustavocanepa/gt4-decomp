/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Picks up to four course lights for the point (x, y, z). Probes the ground under it and returns 0
 * when there is none. If the runway has lights enabled, weighs up to nine lights of the part that
 * the caller's probe names by distance attenuation and spot cone, sorts them by descending weight
 * and copies the first four to `units`, with the colours of attenuated lights scaled by the weight.
 * Without any light, the two light values become 1 and 0; when the runway has no lights enabled
 * they are those of the ground. Names other than ConcourseLighting's are inferred. */
#include "race/concourse_lighting.h"

extern "C" void ConcourseLighting__clear(ConcourseLighting *self) throw();

extern "C" s32 func_00409B68(ConcourseLighting *self, f32 x, f32 y, f32 z, CourseScene *scene, LightProbe *probe) {
    SurfaceHit hit;
    CourseLightTable *table = ((CourseData *)scene->data)->lightTable;
    if (!func_00409A48(scene, &hit, probe, x, y, z))
        return 0;
    Vector3 position;
    position.x = x;
    position.y = y;
    position.z = z;
    Runway *runway = CourseData__getRunway((CourseData *)scene->data);
    if (runway != 0 && runway->hasLights()) {
        LightCandidate found[9];
        RunwayKey key(probe->id);
        s16 *list = func_003E6C60(runway, &key);
        if (list == 0) {
            ConcourseLighting__clear(self);
            self->lightB = 0;
            self->lightA = 1.0f;
            return 1;
        }
        s32 i = runway->lightCount;
        if (i >= 10)
            i = 9;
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
        if (self->count == 0) {
            self->lightB = 0;
            self->lightA = 1.0f;
        }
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
    } else {
        self->lightA = hit.lightA;
        self->lightB = hit.lightB;
    }
    return 1;
}
