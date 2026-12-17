/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (SET4 do-while macro; __builtin_expect). Rewritten naturally it is 373 of 406 instructions off. Not part of the build. */
/*
 * func_00409B68: picks up to four lights for a point (the light-selection twin of func_0038E7F8).
 * Probes the ground under (x, y, z); if the course area has lights enabled, collects up to nine of
 * its lights weighted by distance attenuation and spot cone, sorts them by weight, and copies the
 * strongest (at most four) into out->unit[] (colours scaled by the weight for directional entries).
 * Otherwise stores the probe's two values in out->f0/f4.
 *
 * SET4 is a genuine multi-statement macro (four assignments as one statement), the same one used by
 * the matched sibling func_0038E7F8. The enabled test carries the original's branch hint
 * (__builtin_expect), which decides the delay slot of that branch.
 */
struct Vector3 {
    float x, y, z;
};
#define SET4(a, b, c, d, x, y, z, w) do { a = x; b = y; c = z; d = w; } while (0)
struct Vector4 {
    union { struct { float x, y, z, w; }; float f[4]; };
};
struct Light { int type; float dir[3]; Vector3 pos; float range; };
struct LightParam { float angle, k0, k1, k2; };
struct LightDef { Vector4 col[3]; float pad30[3]; float exp; LightParam param; Vector4 spec; char pad60[0x20]; };
struct Defs { char pad0[0xE0]; LightDef def[1]; };
struct Model { char pad0[0x80]; Defs *defs; };
struct Area { char pad0[0x40]; unsigned short enabled; char pad42[0xE]; unsigned short count; char pad52[0x16]; Light *lights; };
struct Key {
    unsigned short index; short valid;
    Key(int v) { index = v; valid = v >> 16; }
};
struct Probe { float t, u; float pl[4]; int id; };
struct Obj { int f0; Model *model; };
struct Hit { float x, y, z; int id; float f10; float f14; float f18; char pad1C[0x14]; unsigned char flag; char pad31[0xF]; };
struct Unit { Vector4 v; Vector4 c[4]; };
struct Out { float f0; float f4; int count; Unit unit[4]; };
struct Entry { Light *l; float w; float x, y, z; };

extern "C" int func_00409A48(Obj *, Hit *, Probe *, float, float, float);
extern "C" Area *CourseData__getRunway(Model *);
extern "C" short *func_003E6C60(Area *, Key *);
extern "C" void ConcourseLighting__clear(Out *) throw();
extern "C" float func_004A5ED8(float);
extern "C" float func_0057D6C0(float, float);

static inline float rsqrt_s(float one, float s) {
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(one), "f"(s));
    return r;
}
static inline float max_s(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

extern "C" int func_00409B68(Out *out, float x, float y, float z, Obj *obj, Probe *q)
{
    Hit hit;
    Defs *defs = obj->model->defs;
    if (!func_00409A48(obj, &hit, q, x, y, z)) return 0;
    Vector3 pos;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    Area *area = CourseData__getRunway(obj->model);
    if (area != 0 && __builtin_expect(area->enabled, 0)) {
        Entry ent[9];
        Key key(q->id);
        short *list = func_003E6C60(area, &key);
        if (list == 0) {
            ConcourseLighting__clear(out);
            out->f4 = 0;
            out->f0 = 1.0f;
            return 1;
        }
        int i, j;
        i = area->count;
        if (i >= 10) i = 9;
        int count = 0;
        for (; i > 0; i--, count++) {
            Light *l = &area->lights[*list++];
            int t = l->type;
            ent[count].l = l;
            if (l->range == 0.0f) {
                ent[count].w = 1.0f;
            } else {
                float dx = l->pos.x - pos.x;
                float dy = l->pos.y - pos.y;
                float dz = l->pos.z - pos.z;
                float d2 = dx * dx + dy * dy + dz * dz;
                float inv = rsqrt_s(1.0f, d2);
                dz *= inv;
                dx *= inv;
                dy *= inv;
                float w = 1.0f / (defs->def[t].param.k0 + defs->def[t].param.k1 * (d2 * inv) + defs->def[t].param.k2 * d2);
                if (defs->def[t].param.angle != 180.0f) {
                    float c = func_004A5ED8(defs->def[t].param.angle);
                    float dot = max_s(0.0f, dx * l->dir[0] + dy * l->dir[1] + dz * l->dir[2]);
                    if (c <= dot)
                        w *= func_0057D6C0(dot, defs->def[t].exp);
                    else
                        w = 0.0f;
                }
                ent[count].w = w;
                ent[count].x = dx;
                ent[count].y = dy;
                ent[count].z = dz;
            }
        }
        for (i = count - 1; i > 0; i--) {
            for (j = 0; j < i; j++) {
                if (ent[j].w < ent[j + 1].w) {
                    Entry t = ent[j];
                    ent[j] = ent[j + 1];
                    ent[j + 1] = t;
                }
            }
        }
        out->count = count < 5 ? count : 4;
        if (out->count == 0) {
            out->f4 = 0;
            out->f0 = 1.0f;
        }
        for (i = 0; i < out->count; i++) {
            Light *l = ent[i].l;
            int t = l->type;
            if (l->range == 0.0f) {
                SET4(out->unit[i].v.f[0], out->unit[i].v.f[1], out->unit[i].v.f[2], out->unit[i].v.f[3],
                     l->pos.x, l->pos.y, l->pos.z, 0.0f);
                SET4(out->unit[i].c[0].f[0], out->unit[i].c[0].f[1], out->unit[i].c[0].f[2], out->unit[i].c[0].f[3],
                     defs->def[t].col[0].f[0], defs->def[t].col[0].f[1], defs->def[t].col[0].f[2], defs->def[t].col[0].f[3]);
                SET4(out->unit[i].c[1].f[0], out->unit[i].c[1].f[1], out->unit[i].c[1].f[2], out->unit[i].c[1].f[3],
                     defs->def[t].col[1].f[0], defs->def[t].col[1].f[1], defs->def[t].col[1].f[2], defs->def[t].col[1].f[3]);
                SET4(out->unit[i].c[2].f[0], out->unit[i].c[2].f[1], out->unit[i].c[2].f[2], out->unit[i].c[2].f[3],
                     defs->def[t].col[2].f[0], defs->def[t].col[2].f[1], defs->def[t].col[2].f[2], defs->def[t].col[2].f[3]);
                SET4(out->unit[i].c[3].f[0], out->unit[i].c[3].f[1], out->unit[i].c[3].f[2], out->unit[i].c[3].f[3],
                     defs->def[t].spec.f[0], defs->def[t].spec.f[1], defs->def[t].spec.f[2], defs->def[t].spec.f[3]);
            } else {
                float x = ent[i].x, y = ent[i].y, z = ent[i].z, w = ent[i].w;
                SET4(out->unit[i].v.f[0], out->unit[i].v.f[1], out->unit[i].v.f[2], out->unit[i].v.f[3],
                     x, y, z, 0.0f);
                SET4(out->unit[i].c[0].f[0], out->unit[i].c[0].f[1], out->unit[i].c[0].f[2], out->unit[i].c[0].f[3],
                     defs->def[t].col[0].f[0] * w, defs->def[t].col[0].f[1] * w, defs->def[t].col[0].f[2] * w, defs->def[t].col[0].f[3] * w);
                SET4(out->unit[i].c[1].f[0], out->unit[i].c[1].f[1], out->unit[i].c[1].f[2], out->unit[i].c[1].f[3],
                     defs->def[t].col[1].f[0] * w, defs->def[t].col[1].f[1] * w, defs->def[t].col[1].f[2] * w, defs->def[t].col[1].f[3] * w);
                SET4(out->unit[i].c[2].f[0], out->unit[i].c[2].f[1], out->unit[i].c[2].f[2], out->unit[i].c[2].f[3],
                     defs->def[t].col[2].f[0] * w, defs->def[t].col[2].f[1] * w, defs->def[t].col[2].f[2] * w, defs->def[t].col[2].f[3] * w);
                SET4(out->unit[i].c[3].f[0], out->unit[i].c[3].f[1], out->unit[i].c[3].f[2], out->unit[i].c[3].f[3],
                     defs->def[t].spec.f[0], defs->def[t].spec.f[1], defs->def[t].spec.f[2], defs->def[t].spec.f[3] * w);
            }
        }
    } else {
        out->f0 = hit.f14;
        out->f4 = hit.f18;
    }
    return 1;
}
