/* compiler: ee-gcc2.96-nsa-nogcse */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (AVOID/MID macros writing shared function-scope temporaries; float temporaries reused for unrelated values; single-use pointers sa/sb/pz). Rewritten naturally it is 230 of 288 instructions off. Not part of the build. */
/*
 * func_003CE4A0 (race unit 0x3CCAE0, inferred): places a pit crew member's camera/target channel
 * (ch[4]) for car idx by mode: beside the car, nudging z away from two neighbouring slots.
 *
 * Shape notes: AVOID/MID are macros whose out-parameters are the caller's own temporaries, so one
 * function-scope float spans the second nudge and the middle step. Case 0 shares the z value (z)
 * and case 2 the slot value (s); each shared temporary is one global pseudo whose priority and
 * conflicts give the original's $f2/$f3 choice in both cases (inline functions returning the value
 * keep separate pseudos and swap them).
 */
#include "types.h"

static inline f32 fmaxs(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 fmins(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

struct V3 { f32 x, y, z; };
struct VEntry { s16 delta; s16 index; void *(*fn)(void *); };
struct VObj { char pad[8]; VEntry *vtbl; };
struct Item { char pad[0x2880]; VObj *obj; };
struct List { char pad[8]; Item **items; };
struct World { char pad[0x60]; List *list; };
struct Owner { World *world; };
struct Res { char pad[0x50]; char *p50; };
struct Channel { f32 f0; f32 a, b, c, d; f32 e; char pad[0x178 - 0x18]; };
struct Group { Channel ch[6]; char pad[0x8D0 - 6 * 0x178]; };
struct Pitmen {
    void *info;
    char pad4[0x3E4 - 4];
    Group groups[6];
    char padx[0x9658 - 0x3E4 - 6 * 0x8D0];
    s32 modes[6];
};

extern "C" s32 func_0034C190(Owner *);
extern "C" f32 func_003F3720(s32, void *);
extern "C" f32 func_003F3738(s32, void *);
extern "C" f32 func_0057D118(f32, f32);

static inline void set(Channel *c, f32 a, f32 b, f32 cc, f32 d) { c->a = a; c->b = b; c->c = cc; c->d = d; }

static inline void avoid(f32 *z, f32 v, f32 *slot) {
    *z = v;
    f32 sv = *slot;
    if (__builtin_fabsf(*z - sv) < 0x1.cccccc0p-2f) {
        if (sv < *z) {
            *z = sv + 0x1.fffffep-2f;
        } else {
            *z = sv - 0x1.fffffep-2f;
        }
    }
}

#define AVOID(zp, v, sv, slot) { \
    f32 *z_ = (zp); \
    sv = *(slot); \
    v = *z_; \
    if (__builtin_fabsf(v - sv) < 0x1.cccccc0p-2f) { \
        if (sv < v) { \
            *z_ = sv + 0x1.fffffep-2f; \
        } else { \
            *z_ = sv - 0x1.fffffep-2f; \
        } \
    } \
}
#define MID(zp, v, av, a, b) { \
    f32 *z_ = (zp); \
    v = *z_; \
    av = *(a); \
    if (__builtin_fabsf(v - av) < 0x1.cccccc0p-2f) { \
        *z_ = (av + *(b)) * 0.5f; \
        v = *z_; \
    } \
}

extern "C" void func_003CE4A0(Pitmen *self, s32 idx, Owner *owner) {
    s32 h = func_0034C190(owner);
    VObj *obj = owner->world->list->items[idx]->obj;
    Group *g = &self->groups[idx];
    VEntry *e = &obj->vtbl[10];
    Res *r = (Res *)e->fn((char *)obj + e->delta);
    char *t = r->p50;
    if (t != 0) {
        f32 *pos = (f32 *)(t + 0xAC);
        V3 p;
        switch (self->modes[idx]) {
        case 0:
        case 3: {
            p.x = func_003F3738(h, t) * 0.5f + 0.1f;
            p.y = 0.0f;
            f32 *sa = &g->ch[1].c;
            f32 z, s1, s2;
            avoid(&p.z, pos[2], sa);
            f32 *sb = &g->ch[3].c;
            AVOID(&p.z, z, s1, sb);
            f32 *pz = &p.z;
            MID(pz, z, s2, sa, sb);
            f32 a = 0x1.2d958p+2f - fmins(fmaxs(func_0057D118(z - pos[2], 0.1f), -0x1.0c131cp-1f), 0x1.0c131cp-1f);
            set(&g->ch[4], p.x, p.y, *pz, a);
            break;
        }
        case 1: {
            f32 px = pos[0];
            f32 py = func_003F3720(h, t) + 0.1f;
            set(&g->ch[4], px, 0.0f, py, 0x1.921cacp+1f);
            break;
        }
        case 2: {
            p.x = -func_003F3738(h, t) * 0.5f - 0.1f;
            p.y = 0.0f;
            f32 z1, z, s;
            avoid(&p.z, pos[2], &g->ch[0].c);
            f32 *sb = &g->ch[2].c;
            AVOID(&p.z, z1, s, sb);
            f32 *pz = &p.z;
            MID(pz, z, s, &g->ch[0].c, sb);
            f32 a = fmins(fmaxs(func_0057D118(z - pos[2], 0.1f), -0x1.0c131cp-1f), 0x1.0c131cp-1f) + 0x1.921cacp+0f;
            set(&g->ch[4], p.x, p.y, *pz, a);
            break;
        }
        }
    }
}
