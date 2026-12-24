/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_003CE4A0: places channel 4 of car idx's pit crew group (position and angle) from the car's position,
 * by the mode stored in modes[idx]. Mode 1 uses the car's x, y 0 and func_003F3720 + 0.1 as z, at a fixed
 * angle. Modes 0/3 and 2 stand at x = +/-(func_003F3738 / 2 + 0.1), y 0, at the car's z pushed clear of the
 * two crew channels on that side; if that still crowds the first one, z becomes the midpoint of the two. The
 * angle then turns towards the car's z, limited to 30 degrees either way. Does nothing when the entry has no
 * car. Names are inferred.
 */
#include "types.h"

static inline f32 fmaxs(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 fmins(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

struct V3 { union { struct { f32 x, y, z; }; f32 values[3]; }; f32 &operator[](int i) { return values[i]; } };
struct VEntry { s16 delta; s16 index; void *(*fn)(void *); };
struct VObj { char pad[8]; VEntry *vtbl; };
struct Item { char pad[0x2880]; VObj *obj; };
struct List { char pad[8]; Item **items; };
struct World { char pad[0x60]; List *list; };
struct Owner { World *world; };
struct Car { char pad[0xAC]; V3 pos; };
struct Res { char pad[0x50]; Car *car; };
struct Channel { f32 f0; V3 pos; f32 angle; f32 e; char pad[0x178 - 0x18]; };
struct Group { Channel ch[6]; char pad[0x8D0 - 6 * 0x178]; };
struct Pitmen {
    void *info;
    char pad4[0x3E4 - 4];
    Group groups[6];
    char padx[0x9658 - 0x3E4 - 6 * 0x8D0];
    s32 modes[6];
};

extern "C" s32 func_0034C190(s32, s32);
extern "C" f32 func_003F3720(void *);
extern "C" f32 func_003F3738(void *);
extern "C" f32 func_0057D118(f32, f32);

static const f32 kMinGap = 0x1.cccccc0p-2f;
static const f32 kHalfGap = 0x1.fffffep-2f;

static inline void set(Channel *c, f32 x, f32 y, f32 z, f32 angle) { c->pos.x = x; c->pos.y = y; c->pos.z = z; c->angle = angle; }

static inline f32 clampAngle(f32 a) { return fmins(fmaxs(a, -0x1.0c131cp-1f), 0x1.0c131cp-1f); }

extern "C" void func_003CE4A0(Pitmen *self, s32 idx, Owner *owner) {
    void *h = (void *)func_0034C190((s32)owner, idx);
    VObj *obj = owner->world->list->items[idx]->obj;
    Group *g = &self->groups[idx];
    VEntry *e = &obj->vtbl[10];
    Res *r = (Res *)e->fn((char *)obj + e->delta);
    Car *car = r->car;
    if (car != 0) {
        const V3 &pos = car->pos;
        V3 p;
        switch (self->modes[idx]) {
        case 0:
        case 3: {
            p.x = func_003F3738(h) * 0.5f + 0.1f;
            p.y = 0.0f;
            p[2] = pos.z;
            f32 slot = g->ch[1].pos[2];
            if (__builtin_fabsf(p[2] - slot) < kMinGap) {
                if (slot < p[2]) {
                    p[2] = slot + kHalfGap;
                } else {
                    p[2] = slot - kHalfGap;
                }
            }
            slot = g->ch[3].pos[2];
            f32 z = p[2];
            if (__builtin_fabsf(z - slot) < kMinGap) {
                if (slot < z) {
                    p[2] = slot + kHalfGap;
                } else {
                    p[2] = slot - kHalfGap;
                }
            }
            slot = g->ch[1].pos[2];
            z = p[2];
            if (__builtin_fabsf(z - slot) < kMinGap) {
                p[2] = (slot + g->ch[3].pos[2]) * 0.5f;
                z = p[2];
            }
            f32 a = 0x1.2d958p+2f - clampAngle(func_0057D118(z - pos.z, 0.1f));
            set(&g->ch[4], p.x, p.y, p[2], a);
            break;
        }
        case 1: {
            f32 x = pos.x;
            f32 z = func_003F3720(h) + 0.1f;
            set(&g->ch[4], x, 0.0f, z, 0x1.921cacp+1f);
            break;
        }
        case 2: {
            p.x = -func_003F3738(h) * 0.5f - 0.1f;
            p.y = 0.0f;
            p[2] = pos.z;
            f32 slot = g->ch[0].pos[2];
            if (__builtin_fabsf(p[2] - slot) < kMinGap) {
                if (slot < p[2]) {
                    p[2] = slot + kHalfGap;
                } else {
                    p[2] = slot - kHalfGap;
                }
            }
            slot = g->ch[2].pos[2];
            f32 z = p[2];
            if (__builtin_fabsf(z - slot) < kMinGap) {
                if (slot < z) {
                    p[2] = slot + kHalfGap;
                } else {
                    p[2] = slot - kHalfGap;
                }
            }
            slot = g->ch[0].pos[2];
            z = p[2];
            if (__builtin_fabsf(z - slot) < kMinGap) {
                p[2] = (slot + g->ch[2].pos[2]) * 0.5f;
                z = p[2];
            }
            f32 a = clampAngle(func_0057D118(z - pos.z, 0.1f)) + 0x1.921cacp+0f;
            set(&g->ch[4], p.x, p.y, p[2], a);
            break;
        }
        }
    }
}
