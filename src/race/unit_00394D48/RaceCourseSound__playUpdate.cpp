/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * RaceCourseSound::playUpdate(RaceOrganization &) (GT HD name).
 *
 * Inferred: per-frame update of the course ambience sounds. Each car is
 * positioned and fed to the course rumble model, and the runway attribute
 * under it (flags 0x8/0x10 = right/left kerb side) picks the wind channels and
 * a pad vibration level that eases toward its target by at most 1/36 a frame.
 * Then the five rumble channels, the four wind players and the engine player
 * are played with the master volume; with more than one car the channels play
 * centred at their peak level.
 */
#include "types.h"

struct VEntry { s16 delta, index; void *fn; };
struct Vec4 { f32 x, y, z, w; };
struct Channel { f32 left, right, pitch; };
struct Key { s16 lo, hi; };
struct Hit {
    char pad0[0x10];
    s32 flags;
    char pad14[0x2C - 0x14];
    Key key;
    f32 x, y, z;
};

struct SePlayer { char pad0[0x20]; s32 active; };
struct Cars { VEntry *vt; char pad4[0x9B8 - 4]; s32 count; };
struct Org { char pad0[0x60]; void *entries; char pad64[0x80 - 0x64]; void *course; void *view; };
struct Course { char pad0[0x4]; void *data; };
struct Slot { s32 on; struct { char pad0[0x3C]; f32 level; } *info; };
struct Rumble { char pad0[0x14]; Slot *front; Slot *rear; };
struct CourseData { char pad0[0x8C]; Rumble *rumble; };
struct View { char pad0[0x64]; VEntry *vt; };

struct RaceCourseSound {
    s32 f0;
    SePlayer channels[5];
    SePlayer wind[4];
    SePlayer engine;
    f32 level;
};

extern "C" {
void RaceCourseSound__playStart(RaceCourseSound *);
void RaceCourseSound__playStop(RaceCourseSound *, s32);
void func_00372080(Cars *, s32);
void *CourseData__getRunway(CourseData *);
void RaceEntryBase__sortByRank(void *);
void func_00457700(Channel *);
void func_00457738(Channel *, void *);
void func_00457F60(Rumble *, void *, Org *, Vec4 *, Vec4 *, Vec4 *);
s32 GT4Course__RunwayData__search(void *, Hit *, Vec4 *);
f32 RaceCarSound__getMasterVolume(void);
void func_0055CD18(void *, s32, s32, s32);
void SePlayer__Play(SePlayer *, f32, f32, s32, s32, f32, s32);
}
extern char SDDRV__VoiceSystem__master_[];
extern f32 RaceCarSound__external_volume_;

static inline f32 fmax(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 fmin(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

static inline s32 imin(s32 a, s32 b) { return b < a ? b : a; }

static inline s32 toFixed(f32 v) {
    f32 a = v < 0.0f ? -v : v;
    if (1.0f <= a)
        return 0x7FFFFFFE;
    return imin((s32)(a * 2147483647.0f), 0x7FFFFFFE);
}

static inline f32 clampUnit(f32 x) {
    if (x < -1.0f)
        return -1.0f;
    if (1.0f < x)
        return 1.0f;
    return x;
}

#define VCALL(obj, off, type, args...) \
    ({ VEntry *e_ = (VEntry *)((char *)(obj)->vt + (off)); ((type)e_->fn)((char *)(obj) + e_->delta, args); })
#define VCALL0(obj, off, type) \
    ({ VEntry *e_ = (VEntry *)((char *)(obj)->vt + (off)); ((type)e_->fn)((char *)(obj) + e_->delta); })

extern "C" void RaceCourseSound__playUpdate(RaceCourseSound *self, Org *org) {
    CourseData *data = (CourseData *)((Course *)org->course)->data;
    Rumble *rumble = data->rumble;
    if (rumble == 0)
        return;
    View *view = (View *)org->view;
    Cars *cars = VCALL(view, 0xD0, Cars *(*)(char *, s32), 0);
    if (VCALL0(cars, 0x100, s32 (*)(char *)) == 0) {
        RaceCourseSound__playStop(self, 0);
        RaceCourseSound__playStart(self);
        return;
    }
    s32 mode = 0; // vibration: 0 none, 1 kerb, 2 right kerb
    s32 n = cars->count;
    void *runway = CourseData__getRunway(data);
    f32 left = 0.0f; // wind levels from the kerb sides
    f32 right = left;
    RaceEntryBase__sortByRank(org->entries);
    Channel ch[5]; // rumble channels: front, rear, three more
    func_00457700(ch);
    s32 i;
    for (i = 0; i < n; i++) {
        func_00372080(cars, i);
        Vec4 pos;
        pos.x = VCALL(cars, 0x20, f32 (*)(char *, f32), 0.0f);
        pos.y = VCALL(cars, 0x28, f32 (*)(char *, f32), 0.0f);
        pos.z = VCALL(cars, 0x30, f32 (*)(char *, f32), 0.0f);
        pos.w = 1.0f;
        f32 *m = VCALL0(cars, 0xF8, f32 *(*)(char *));
        Vec4 dir;
        dir.x = m[0];
        dir.y = m[4];
        dir.z = m[8];
        dir.w = 1.0f;
        Vec4 vel;
        if (VCALL0(cars, 0x100, s32 (*)(char *)) != 0) {
            vel.x = pos.x - VCALL(cars, 0xE0, f32 (*)(char *, s32), 1);
            vel.y = pos.y - VCALL(cars, 0xE8, f32 (*)(char *, s32), 1);
            vel.z = pos.z - VCALL(cars, 0xF0, f32 (*)(char *, s32), 1);
            vel.w = 1.0f;
        } else {
            vel.x = 0.0f;
            vel.y = 0.0f;
            vel.z = 0.0f;
            vel.w = 1.0f;
        }
        char out[0x40];
        func_00457F60(rumble, out, org, &pos, &dir, &vel);
        Hit hit;
        Key *key = &hit.key;
        key->lo = -1;
        hit.x = pos.x;
        hit.y = pos.y + 5.0f;
        hit.z = pos.z;
        key->hi = -1;
        s32 flags = GT4Course__RunwayData__search(runway, &hit, &pos) ? hit.flags : 0;
        switch (flags & 0x18) {
        case 0:
            break;
        case 0x18:
            mode = 1;
            break;
        case 0x8:
            right = 1.0f;
            mode = 2;
            break;
        case 0x10:
            left = 1.0f;
            mode = 1;
            break;
        }
        func_00457738(ch, out);
    }
    if (n >= 2)
        mode = 0;
    f32 target = mode ? mode * 0.25f : 0.125f;
    f32 level = self->level;
    f32 d = target - level;
    f32 limit = 0.02777778f;
    if (d < 0.0f)
        d = fmax(d, -limit);
    else
        d = fmin(d, limit);
    level += d;
    self->level = level;
    mode = (s32)(level * 32767.0f);
    func_0055CD18(SDDRV__VoiceSystem__master_, 2, mode, mode);
    Slot *front = rumble->front;
    if (front->on) {
        f32 v = front->info->level;
        ch[0].left = v;
        ch[0].right = v;
        ch[0].pitch = 1.0f;
    }
    Slot *rear = rumble->rear;
    if (rear->on) {
        f32 v = rear->info->level;
        ch[1].left = v;
        ch[1].right = v;
        ch[1].pitch = 1.0f;
    }
    ch[4].pitch = 1.0f;
    ch[3].pitch = 1.0f;
    s32 max = 0x7FFFFFFE;
    f32 vol = RaceCarSound__external_volume_ * RaceCarSound__getMasterVolume();
    for (i = 0; i < 5; i++) {
        s32 active = self->channels[i].active;
        Channel *c = &ch[i];
        if (active == 0)
            continue;
        f32 l = clampUnit(c->left) * vol;
        f32 r = clampUnit(c->right) * vol;
        f32 peak = fmax(l, r);
        f32 pitch = c->pitch;
        if (n != 1) {
            r = peak;
            pitch = 1.0f;
            l = r;
        }
        if (peak < 0.0f)
            peak = -peak;
        s32 power = 0x7FFFFFFE;
        if (!(1.0f <= peak))
            power = imin((s32)(peak * 2147483647.0f), max);
        SePlayer__Play(&self->channels[i], l, r, power, 0, pitch, 0x40);
    }
    right *= vol;
    left *= vol;
    s32 pr = toFixed(right);
    s32 pl = toFixed(left);
    f32 zero = 0.0f;
    f32 full = 1.0f;
    SePlayer__Play(&self->wind[0], right, zero, pr, 0, full, 0x40);
    SePlayer__Play(&self->wind[1], zero, right, pr, 0, full, 0x40);
    SePlayer__Play(&self->wind[2], zero, left, pl, 0, full, 0x40);
    SePlayer__Play(&self->wind[3], left, zero, pl, 0, full, 0x40);
    f32 engine = zero;
    s32 flags = VCALL0(cars, 0x130, s32 (*)(char *));
    if (flags & 1)
        engine = full;
    SePlayer__Play(&self->engine, engine, engine, toFixed(engine), 0, 1.0f, 0x40);
}
