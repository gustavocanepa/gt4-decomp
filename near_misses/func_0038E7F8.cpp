/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (SET4 do-while macro; X/Y/Z/W reference accessors; one counter reused across three loops; bool use local; scaling and store order). Rewritten naturally it is 291 of 504 instructions off. Not part of the build. */
/*
 * func_0038E7F8 (inferred): picks the lights for an object. Reads its position (vfn 0x88) and a
 * direction (vfn 0x28), collects up to nine runway lights into a list weighted by distance, sorts
 * it, copies the nearest (at most four) into the object's light slots (colours scaled by the weight
 * for the second kind) and adds point lights to a list of at most six.
 *
 * Shape notes: the colour rows are copied with SET4, a four-value macro; its do/while(0) body is a
 * scheduling block, so each row's four direct field reads (one address add each) stay with their
 * loads, as in the original's register pattern. One counter `n` serves the sort, slot and
 * point-light loops (it lives in $s3 across the calls), and the slot stores index self->d[n]
 * directly, which sets the order loop strength-reduction gives the slot loop's pointers.
 */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef float f32;

static inline f32 frsq(f32 a, f32 b) {
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 fmax(f32 a, f32 b) {
    f32 r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 fsqrt(f32 a) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a));
    return r;
}

/* Sets four floats as one statement group (a multi-statement macro, like VU_SET_VF elsewhere in the code). */
#define SET4(a, b, c, d, x, y, z, w) do { a = x; b = y; c = z; d = w; } while (0)

struct Id {
    s16 lo;
    s16 hi;
    Id() {
        lo = -1;
        hi = -1;
    }
    Id(s32 k) {
        lo = k;
        hi = k >> 16;
    }
    s32 get() const { return (hi << 16) | (u16)lo; }
};

struct Pos {
    s32 key;
    f32 x;
    f32 y;
};

struct Vec {
    f32 x, y, z, w;
};

struct Found {
    char pad0[0x14];
    f32 y;
    f32 x;
    char pad1C[0x2C - 0x1C];
    Id id;
};

struct Light {
    s32 idx;
    f32 dir[3];
    f32 pos[3];
    f32 type;
};

struct Runway {
    char pad0[0x40];
    u16 f40;
    char pad42[0x50 - 0x42];
    u16 count;
    char pad52[0x68 - 0x52];
    Light *lights;
};

struct Atten {
    f32 angle;
    f32 k0;
    f32 k1;
};

struct V3 {
    f32 x, y, z;
};

struct V4 {
    f32 v[4];
    f32 &X() { return v[0]; }
    f32 &Y() { return v[1]; }
    f32 &Z() { return v[2]; }
    f32 &W() { return v[3]; }
};

struct LightParam {
    V4 c[3];
    V3 a;
    f32 exponent;
    Atten b;
    f32 k2;
    f32 c3[4];
    V4 c4;
    f32 pad[4];
};

struct Sub {
    char pad0[0xE0];
    LightParam lp[1];
};

struct Env {
    char pad0[0x80];
    Sub *sub;
};

struct Entry {
    Light *light;
    f32 w;
    f32 x;
    f32 y;
    f32 z;
};

struct Dst {
    f32 pos[4];
    V4 c[3];
    f32 c3[4];
};

struct G {
    f32 pos[4];
    f32 col[4];
    f32 s;
    f32 t;
};

struct Self {
    Dst d[4];
    G g[6];
    s32 n;
    s32 m;
    s32 flag;
    Sub *sub;
    f32 f240;
    f32 f244;
};

struct VEntry {
    s16 delta;
    s16 index;
    void *fn;
};

struct Obj {
    VEntry *vtbl;
};

extern "C" Runway *CourseData__getRunway(Env *);
extern "C" s32 GT4Course__RunwayData__search(Runway *, Found *, Vec *);
extern "C" s16 *func_003E6C60(Runway *, Id *);
extern "C" f32 func_004A5ED8(f32);
extern "C" f32 func_0057D6C0(f32, f32);

extern "C" void func_0038E7F8(Self *self, Env *env, Obj *obj, f32 time) {
    Sub *sub = env->sub;
    self->sub = sub;
    Runway *runway = CourseData__getRunway(env);
    self->n = 0;
    self->flag = 0;
    VEntry *e88 = (VEntry *)((char *)obj->vtbl + 0x88);
    Pos p = ((Pos (*)(char *))e88->fn)((char *)obj + e88->delta);
    if (p.key < 0) {
        VEntry *e28 = (VEntry *)((char *)obj->vtbl + 0x28);
        Vec v = ((Vec (*)(char *, f32))e28->fn)((char *)obj + e28->delta, time);
        Found f;
        if (GT4Course__RunwayData__search(runway, &f, &v) == 0)
            return;
        p.key = f.id.get();
        p.x = f.x;
        p.y = f.y;
    }
    bool use = runway->f40 != 0;
    if (use) {
    if (p.key < 0)
        return;
    VEntry *e28 = (VEntry *)((char *)obj->vtbl + 0x28);
    const Vec &v = ((Vec (*)(char *, f32))e28->fn)((char *)obj + e28->delta, time);
    s16 *list;
    {
        Id id(p.key);
        list = func_003E6C60(runway, &id);
    }
    if (list == 0)
        return;
    s32 n = runway->count;
    if (n >= 10)
        n = 9;
    Entry ent[9];
    s32 i = 0;
    for (; n > 0; n--, i++) {
        Light *l = &runway->lights[*list++];
        s32 idx = l->idx;
        ent[i].light = l;
        if (l->type == 0.0f) {
            ent[i].w = 1.0f;
        } else {
            f32 dx = l->pos[0] - v.x;
            f32 dy = l->pos[1] - v.y;
            f32 dz = l->pos[2] - v.z;
            f32 d2 = dx * dx + dy * dy + dz * dz;
            f32 inv = frsq(1.0f, d2);
            dz *= inv;
            dx *= inv;
            dy *= inv;
            f32 w = 1.0f / (sub->lp[idx].b.k0 + sub->lp[idx].b.k1 * (d2 * inv) + sub->lp[idx].k2 * d2);
            if (sub->lp[idx].b.angle != 180.0f) {
                f32 c = func_004A5ED8(sub->lp[idx].b.angle);
                f32 dot = fmax(0.0f, dx * l->dir[0] + dy * l->dir[1] + dz * l->dir[2]);
                if (c <= dot)
                    w *= func_0057D6C0(dot, sub->lp[idx].exponent);
                else
                    w = 0.0f;
            }
            ent[i].w = w;
            ent[i].x = dx;
            ent[i].y = dy;
            ent[i].z = dz;
        }
    }
    for (n = i - 1; n > 0; n--) {
        for (s32 j = 0; j < n; j++) {
            if (ent[j].w < ent[j + 1].w) {
                Entry t = ent[j];
                ent[j] = ent[j + 1];
                ent[j + 1] = t;
            }
        }
    }
    self->n = i < 5 ? i : 4;
    for (n = 0; n < self->n; n++) {
        Light *l = ent[n].light;
        s32 idx = l->idx;
        if (l->type == 0.0f) {
            self->d[n].pos[0] = l->pos[0];
            self->d[n].pos[1] = l->pos[1];
            self->d[n].pos[2] = l->pos[2];
            self->d[n].pos[3] = 0.0f;
            SET4(self->d[n].c[0].X(), self->d[n].c[0].Y(), self->d[n].c[0].Z(), self->d[n].c[0].W(),
                 sub->lp[idx].c[0].v[0], sub->lp[idx].c[0].v[1], sub->lp[idx].c[0].v[2], sub->lp[idx].c[0].v[3]);
            SET4(self->d[n].c[1].X(), self->d[n].c[1].Y(), self->d[n].c[1].Z(), self->d[n].c[1].W(),
                 sub->lp[idx].c[1].v[0], sub->lp[idx].c[1].v[1], sub->lp[idx].c[1].v[2], sub->lp[idx].c[1].v[3]);
            SET4(self->d[n].c[2].X(), self->d[n].c[2].Y(), self->d[n].c[2].Z(), self->d[n].c[2].W(),
                 sub->lp[idx].c[2].v[0], sub->lp[idx].c[2].v[1], sub->lp[idx].c[2].v[2], sub->lp[idx].c[2].v[3]);
            SET4(self->d[n].c3[0], self->d[n].c3[1], self->d[n].c3[2], self->d[n].c3[3],
                 sub->lp[idx].c3[0], sub->lp[idx].c3[1], sub->lp[idx].c3[2], sub->lp[idx].c3[3]);
        } else {
            self->d[n].pos[0] = ent[n].x;
            self->d[n].pos[1] = ent[n].y;
            self->d[n].pos[2] = ent[n].z;
            self->d[n].pos[3] = 0.0f;
            f32 w = ent[n].w;
            SET4(self->d[n].c[0].X(), self->d[n].c[0].Y(), self->d[n].c[0].Z(), self->d[n].c[0].W(),
                 sub->lp[idx].c[0].v[0] * w, sub->lp[idx].c[0].v[1] * w, sub->lp[idx].c[0].v[2] * w, sub->lp[idx].c[0].v[3] * w);
            SET4(self->d[n].c[1].X(), self->d[n].c[1].Y(), self->d[n].c[1].Z(), self->d[n].c[1].W(),
                 sub->lp[idx].c[1].v[0] * w, sub->lp[idx].c[1].v[1] * w, sub->lp[idx].c[1].v[2] * w, sub->lp[idx].c[1].v[3] * w);
            SET4(self->d[n].c[2].X(), self->d[n].c[2].Y(), self->d[n].c[2].Z(), self->d[n].c[2].W(),
                 sub->lp[idx].c[2].v[0] * w, sub->lp[idx].c[2].v[1] * w, sub->lp[idx].c[2].v[2] * w, sub->lp[idx].c[2].v[3] * w);
            SET4(self->d[n].c3[0], self->d[n].c3[1], self->d[n].c3[2], self->d[n].c3[3],
                 sub->lp[idx].c3[0], sub->lp[idx].c3[1], sub->lp[idx].c3[2], sub->lp[idx].c3[3] * w);
        }
    }
    self->m = 0;
    for (n = 0; n < i && self->m < 6; n++) {
        Light *l = ent[n].light;
        s32 idx = l->idx;
        if (l->type != 0.0f) {
            self->g[self->m].s = fsqrt(ent[n].w);
            self->g[self->m].t = sub->lp[idx].a.x;
            self->g[self->m].pos[0] = l->pos[0];
            self->g[self->m].pos[1] = l->pos[1];
            self->g[self->m].pos[2] = l->pos[2];
            self->g[self->m].pos[3] = 1.0f;
            SET4(self->g[self->m].col[0], self->g[self->m].col[1], self->g[self->m].col[2], self->g[self->m].col[3],
                 sub->lp[idx].c4.v[0], sub->lp[idx].c4.v[1], sub->lp[idx].c4.v[2], sub->lp[idx].c4.v[3]);
            self->m++;
        }
    }
    self->flag = 1;
    } else {
        f32 x = p.x;
        self->n = 1;
        self->f240 = p.y;
        self->f244 = x;
        self->flag = 0;
    }
}
