/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Fills one frame's sound parameters for a car: volumes, pitches, positions and 11 levels. The mixer
 * func_00392640 reads them. Called from RacePS2Base::updateRace. The original name is unknown
 * (knowledge/race-car-sound.md). */
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

struct Vec { f32 x, y, z, w; } __attribute__((aligned(16)));
struct VoiceParam { f32 volume; f32 pitch; f32 f8; };
struct PlayerParam { f32 volume; f32 pitch; };
struct GroupParam { Vec pos; char pad10[0x14]; PlayerParam players[11]; char pad7C[4]; };
/* The frame's sound parameters, read by the mixer func_00392640. */
struct Info {
    s32 active;
    s32 key;
    f32 scale;
    char padC[4];
    Vec pos[3];
    s32 posIndex[3];
    VoiceParam voices[2];
    PlayerParam players[2];
    VoiceParam voice2;
    PlayerParam smooth[3];
    char pad98[8];
    GroupParam groups[4];
    f32 levels[11];
};

struct Engine {
    char pad0[0x4F8];
    u16 f4F8;
    u16 rpm;
    char pad4FC[0x504 - 0x4FC];
    f32 f504;
    char pad508[0x604 - 0x508];
    u8 volume0;
    u8 volume1;
    u8 volume2;
};
struct Automobile { char pad0[0x104]; Engine engine; };

/* Virtual table entries: this adjustment, then the function. */
struct Slot { s16 delta; s16 index; void *fn; };
struct Camera {
    char *vt;
    char pad4[0x1C - 4];
    s16 target;
    char pad1E[0x9B8 - 0x1E];
    s32 count;
};
struct CameraTarget { char pad0[0x1C]; s16 id; char pad1E[0x19C - 0x1E]; };

struct RaceEntryCar {
    char pad0[0x14];
    s32 index;
    Automobile *car_;
    char pad1C[0x198 - 0x1C];
    s32 f198;
    char pad19C[0x2900 - 0x19C];
    char sound[1];
    /* Held as a reference by the caller: the car pointer is then unchanging, so its stack reloads
       may pass the parameter stores (as in the original). */
    Automobile &automobile() const { return *car_; }
};

static inline Slot *slot(Camera *c, int off) { return (Slot *)(c->vt + off); }
static inline s32 callInt(Camera *c, int off) {
    Slot *s = slot(c, off);
    return ((s32 (*)(char *))s->fn)((char *)c + s->delta);
}
static inline s32 callIntPtr(Camera *c, int off, void *a) {
    Slot *s = slot(c, off);
    return ((s32 (*)(char *, void *))s->fn)((char *)c + s->delta, a);
}
static inline f32 callFloat(Camera *c, int off) {
    Slot *s = slot(c, off);
    return ((f32 (*)(char *))s->fn)((char *)c + s->delta);
}
static inline f32 callFloatF(Camera *c, int off, f32 a) {
    Slot *s = slot(c, off);
    return ((f32 (*)(char *, f32))s->fn)((char *)c + s->delta, a);
}
static inline f32 callFloatI(Camera *c, int off, s32 a) {
    Slot *s = slot(c, off);
    return ((f32 (*)(char *, s32))s->fn)((char *)c + s->delta, a);
}
static inline void callVoidF(Camera *c, int off, f32 a) {
    Slot *s = slot(c, off);
    ((void (*)(char *, f32))s->fn)((char *)c + s->delta, a);
}

extern "C" void RaceCarSound__playStop(void *, s32);
extern "C" void RaceCarSound__playStart(void *);
extern "C" void pglMatrixMode(s32);
extern "C" void func_004A7454(void);
extern "C" void func_00372080(Camera *, s32);
extern "C" f32 func_00344798(Automobile *, f32);
extern "C" f32 func_003447F8(Automobile *, f32);
extern "C" f32 func_00344828(Automobile *, f32);
extern "C" f32 func_00344720(Automobile *);
extern "C" f32 func_00344748(Automobile *);
extern "C" f32 func_00344770(Automobile *);
extern "C" void func_004A7AA8(Vec *, Vec *);
extern "C" void func_00391C28(Vec *, f32);
extern "C" u8 func_003FA910(Automobile *);
extern "C" f32 func_003F3A68(s32, s32);
extern "C" f32 func_0034FED0(Automobile *, f32 *);
extern "C" f32 func_0034FBC0(Automobile *, f32 *);
extern "C" f32 func_0034FA90(Automobile *, u16 *);
extern "C" f32 func_00354EB0(Automobile *);
extern "C" s32 func_003B6B78(RaceEntryCar *, s32);
extern "C" s32 func_00579358(void);
extern "C" f32 func_003FA7B8(Automobile *, s32);
extern "C" f32 func_00355950(Automobile *);
extern "C" f32 func_00350500(Automobile *, s32 *, s32 *, s32 *);
extern "C" void func_00344FC0(Automobile *, Vec *, s32, f32);
extern "C" void func_0035FFB0(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_00360028(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003600E8(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_00360158(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003601A8(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_00360200(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003602A0(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003602C8(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003602F0(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_003602F8(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_00360320(Automobile *, s32, f32, f32, f32 *, f32 *);
extern "C" void func_00392640(void *, Info *);
extern Vec D_006A2580;

static inline f32 sqrt_s(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline f32 max_s(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline bool several(Camera *c) { return c->count >= 2; }

static inline void set(PlayerParam &p, f32 volume, f32 pitch) { p.volume = volume; p.pitch = pitch; }
static inline void set(Vec &v, f32 x, f32 y, f32 z, f32 w) { v.x = x; v.y = y; v.z = z; v.w = w; }
static inline void set(s32 *index, s32 a, s32 b, s32 c) { index[0] = a; index[1] = b; index[2] = c; }
static inline s32 seatOf(Automobile *car) { s32 seat = func_003FA910(car); return seat == 4 ? 1 : seat; }
static inline void shift(Vec &v, f32 dz) { v.z += dz; }
static inline void set(VoiceParam &v, f32 volume, f32 pitch, f32 f8) { v.volume = volume; v.pitch = pitch; v.f8 = f8; }
static inline void silence(PlayerParam &p, f32 zero, f32 pitch) { set(p, zero, pitch); }

/*
 * Per-frame car sound update of a race entry (inferred; GT HD's medium-confidence name for this
 * address is func_003B5E80, kept as the symbol). Builds the parameter block that the car sound
 * mixer func_00392640 consumes on the stack:
 *  - starts/stops the sound with the camera, and points a split-screen camera at this car;
 *  - Doppler pitch from the car and camera positions and their previous positions (0x1.618bfp+2,
 *    ~5.52, is the speed of sound per frame);
 *  - a view row (0 in-car, 1/2/3 other views, 4 none) selecting the per-view gains of
 *    func_003F3A68; in the in-car view the three sources are spread along the car and turned
 *    by the camera yaw;
 *  - engine, turbo, idle and wind voices from the engine state, horn, skid, scrape and other
 *    trigger levels;
 *  - for each wheel, its position and eleven wheel sounds filled by the func_0035FFB0..
 *    func_00360320 emitters.
 * The wheel emitters are declared with their float parameters first: the EE passes the same
 * registers, and the original's argument copies follow that order.
 */
extern "C" void func_003B5E80(RaceEntryCar *self, Camera *camera, s32 muted) {
    Info info;
    Vec pos;
    u16 rpm;
    f32 factor;
    info.scale = 1.0f;
    s32 replay = self->f198 == 1;
    void *sound = self->sound;
    if (!callInt(camera, 0x100)) {
        RaceCarSound__playStop(sound, 0);
        RaceCarSound__playStart(sound);
    }
    if (several(camera)) {
        s32 index = self->index;
        if (index < camera->count) {
            pglMatrixMode(0);
            func_004A7454();
            s32 target = index;
            CameraTarget *targets = (CameraTarget *)camera;
            if (target != targets[target].id) {
                if (target == targets[0].id) target = 0;
                else if (target == targets[1].id) target = 1;
            }
            func_00372080(camera, target);
            callVoidF(camera, 0x18, 0.0f);
        }
    }
    Automobile &vehicle = self->automobile();
    Automobile *car = &vehicle;
    Engine *engine = &car->engine;
    f32 one = 1.0f;
    f32 x = func_00344798(car, 0.0f);
    f32 y = func_003447F8(car, 0.0f);
    f32 z = func_00344828(car, 0.0f);
    set(pos, x, y, z, one);
    f32 pitch = one;
    func_004A7AA8(&pos, &pos);
    info.active = callIntPtr(camera, 0x168, self);
    if (callInt(camera, 0x100)) {
        f32 cx = callFloatF(camera, 0x20, 0.0f);
        f32 dx = x - cx;
        f32 cy = callFloatF(camera, 0x28, 0.0f);
        f32 dy = y - cy;
        f32 cz = callFloatF(camera, 0x30, 0.0f);
        f32 dz = z - cz;
        f32 d = sqrt_s(dx * dx + dy * dy + dz * dz);
        if (d == 0.0f) d = 1.0f;
        dx /= d;
        dy /= d;
        dz /= d;
        f32 lx = cx - callFloatI(camera, 0xE0, 1);
        f32 ly = cy - callFloatI(camera, 0xE8, 1);
        f32 lz = cz - callFloatI(camera, 0xF0, 1);
        f32 listener = dx * lx + dy * ly + dz * lz;
        f32 sx = x - func_00344720(car);
        f32 sy = y - func_00344748(car);
        f32 sz = z - func_00344770(car);
        f32 source = dx * sx + dy * sy + dz * sz;
        /* 331.45 m/s, the speed of sound, per 1/60 s frame. */
        pitch = (listener + 0x1.618bfp+2f) / (source + 0x1.618bfp+2f);
    }
    s32 view = 4;
    switch (callInt(camera, 0x108)) {
    case 0:
    case 1:
        view = 1;
        if (info.active) {
            view = 0;
            pos = D_006A2580;
        }
        break;
    case 2:
        view = 2;
        if (!info.active) view = 3;
        break;
    }
    rpm = engine->rpm;
    factor = 0.0f;
    Vec *source = info.pos;
    PlayerParam *wind = &info.smooth[2];
    source[0] = pos;
    source[1] = pos;
    source[2] = pos;
    VoiceParam *voice = info.voices;
    VoiceParam *turbo = &info.voice2;
    VoiceParam *idleVoice = &info.voices[1];
    PlayerParam *engineNoise = &info.players[0];
    PlayerParam *idle = &info.players[1];
    PlayerParam *smooth = info.smooth;
    if (view == 0) {
        shift(source[0], -1.25f);
        shift(source[1], -0.01f);
        shift(source[2], 1.25f);
        f32 yaw = -callFloat(camera, 0x128);
        func_00391C28(&source[0], yaw);
        func_00391C28(&source[1], yaw);
        func_00391C28(&source[2], yaw);
    }
    set(info.posIndex, seatOf(car) - 1, 1, 2);
    voice->volume = func_003F3A68(view, 0) * engine->volume0 * (1.0f / 64);
    voice->pitch = pitch;
    voice->f8 = rpm;
    engineNoise->volume = func_003F3A68(view, 2) * engine->volume2 * (1.0f / 128);
    engineNoise->pitch = engine->f4F8 / 6144.0f;
    idle->volume = func_003F3A68(view, 4) * func_0034FED0(car, &factor);
    idle->pitch = pitch * factor;
    turbo->volume = func_003F3A68(view, 1) * engine->volume1 * (1.0f / 64);
    turbo->pitch = pitch;
    turbo->f8 = rpm;
    smooth[0].volume = func_003F3A68(view, 7) * func_0034FBC0(car, &factor);
    smooth[0].pitch = pitch * factor;
    idleVoice->volume = func_003F3A68(view, 8) * func_0034FA90(car, &rpm);
    idleVoice->pitch = pitch;
    idleVoice->f8 = rpm;
    set(info.smooth[1], 0.0f, pitch);
    f32 on = 0.0f;
    if (view == 0 && func_00354EB0(car) != 0.0) on = 1.0f;
    set(*wind, on, 1.0f);
    info.levels[4] = 0.0f;
    info.levels[5] = 0.0f;
    info.levels[6] = 0.0f;
    s32 horn = func_003B6B78(self, 0);
    info.levels[8] = 0.0f;
    info.levels[9] = 0.0f;
    if (!replay && horn) {
        horn = (func_00579358() & 1) + 1;
        info.levels[8] = horn == 1 ? 3.0f : 0.0f;
        info.levels[9] = horn == 2 ? 3.0f : 0.0f;
    }
    f32 skid = 0.0f;
    if (view == 0) {
        for (s32 i = 0; i < 4; i++) {
            skid = max_s(skid, func_003FA7B8(car, i));
        }
        skid *= func_003F3A68(view, 15) * 2.5f;
    }
    info.levels[7] = skid;
    f32 level10 = 0.0f;
    if (view == 0) level10 = func_00355950(car);
    info.levels[10] = level10;
    info.levels[0] = func_003F3A68(view, 3) * engine->f504;
    f32 scrape = func_003F3A68(view, 5);
    info.levels[1] = 0.0f;
    info.levels[2] = 0.0f;
    info.levels[3] = 0.0f;
    if (info.active && !muted) {
        s32 a, b, c;
        scrape *= func_00350500(car, &a, &b, &c);
        switch (b) {
        case 0: info.levels[1] = scrape; break;
        case 1: info.levels[2] = scrape; break;
        case 2: info.levels[3] = scrape; break;
        }
    }
    /* The original also reads rows 12 and (last) 14 without using them. */
    func_003F3A68(view, 12);
    f32 k0 = func_003F3A68(view, 11);
    f32 k3 = func_003F3A68(view, 14);
    f32 k7 = func_003F3A68(view, 6);
    f32 k4 = func_003F3A68(view, 13);
    f32 k1 = func_003F3A68(view, 9);
    f32 k2 = func_003F3A68(view, 10);
    f32 k8 = func_003F3A68(view, 6);
    f32 k9 = func_003F3A68(view, 6);
    f32 k10 = func_003F3A68(view, 6);
    f32 k5 = func_003F3A68(view, 14);
    f32 k6 = func_003F3A68(view, 14);
    func_003F3A68(view, 14);
    f32 zero = 0.0f;
    s32 wheel = 0;
    for (Info *slice = &info; wheel < 4; wheel++, slice = (Info *)((char *)slice + sizeof(GroupParam))) {
        func_00344FC0(car, &pos, wheel, zero);
        pos.w = 1.0f;
        func_004A7AA8(&pos, &pos);
        Vec *where = &slice->groups[0].pos;
        *where = pos;
        PlayerParam &p0 = slice->groups[0].players[0];
        PlayerParam &p3 = slice->groups[0].players[3];
        PlayerParam &p7 = slice->groups[0].players[7];
        PlayerParam &p4 = slice->groups[0].players[4];
        PlayerParam &p1 = slice->groups[0].players[1];
        PlayerParam &p2 = slice->groups[0].players[2];
        silence(p0, zero, pitch);
        silence(p3, zero, pitch);
        silence(p7, zero, pitch);
        silence(p4, zero, pitch);
        silence(p1, zero, pitch);
        silence(p2, zero, pitch);
        func_0035FFB0(car, wheel, k0, pitch, &p0.volume, &p0.pitch);
        func_00360028(car, wheel, k1, pitch, &p1.volume, &p1.pitch);
        func_003600E8(car, wheel, k2, pitch, &p2.volume, &p2.pitch);
        func_00360158(car, wheel, k3, pitch, &p3.volume, &p3.pitch);
        func_003601A8(car, wheel, k7, pitch, &p7.volume, &p7.pitch);
        func_00360200(car, wheel, k4, pitch, &p4.volume, &p4.pitch);
        PlayerParam &p8 = slice->groups[0].players[8];
        PlayerParam &p9 = slice->groups[0].players[9];
        PlayerParam &p10 = slice->groups[0].players[10];
        PlayerParam &p5 = slice->groups[0].players[5];
        PlayerParam &p6 = slice->groups[0].players[6];
        silence(p8, zero, pitch);
        silence(p9, zero, pitch);
        silence(p10, zero, pitch);
        silence(p5, zero, pitch);
        silence(p6, zero, pitch);
        func_003602A0(car, wheel, k8, pitch, &p8.volume, &p8.pitch);
        func_003602C8(car, wheel, k9, pitch, &p9.volume, &p9.pitch);
        func_003602F0(car, wheel, k10, pitch, &p10.volume, &p10.pitch);
        func_003602F8(car, wheel, k5, pitch, &p5.volume, &p5.pitch);
        func_00360320(car, wheel, k6, pitch, &p6.volume, &p6.pitch);
    }
    func_00392640(sound, &info);
}
