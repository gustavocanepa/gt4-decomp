/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 6 of 483 instructions differ (reported by contributor). Not part of the build. */
/* Outer update of the pit crew: per-team frames, mode changes and slot phases, the update of each team and
   the crew sounds, then the loop that pushes crew members out of the cars' boxes. Names are inferred. */
typedef int s32; typedef float f32;

struct Vec2 {
    f32 x, y;
    f32 &X() { return x; }
    f32 &Y() { return y; }
    const f32 &X() const { return x; }
    const f32 &Y() const { return y; }
    void set(f32 a, f32 b) { X() = a; Y() = b; }
    Vec2 &operator-=(const Vec2 &v) { x = X() - v.X(); y = Y() - v.Y(); return *this; }
};
/* A 2D rotation and translation. */
struct Mat23 {
    f32 m[2][3];
    void transform(Vec2 &out, const f32 &x, f32 y) const {
        out.X() = m[0][0] * x + m[0][1] * y + m[0][2];
        out.Y() = m[1][0] * x + m[1][1] * y + m[1][2];
    }
    void transform(Vec2 &out, const Vec2 &v) const {
        out.X() = m[0][0] * v.X() + m[0][1] * v.Y() + m[0][2];
        out.Y() = m[1][0] * v.X() + m[1][1] * v.Y() + m[1][2];
    }
};
struct Rect {
    Vec2 min, max, point, unk18;
    Rect() __asm__("func_003D34A8");
    void set(f32 l, f32 b, f32 r, f32 t) { min.x = l; min.y = b; max.x = r; max.y = t; }
};
struct Sphere {
    f32 radius;
    Vec2 center;
    Sphere() __asm__("func_003D3490");
};
struct Vec3 { f32 x, y, z; };
struct MotionChannel { f32 time; Vec3 pos; f32 angle; char pad14[0x178 - 0x14]; };
struct MotionSlot { char pad0[0xAA0]; s32 dirty; };
struct Team { char pad0[0x40]; Mat23 worldToPit, pitToWorld, carToWorld, worldToCar; };
struct Latch { s32 now, prev; };
struct Sound { char pad[4]; };
struct Pitmen {
    char pad0[0xB4];
    s32 state[6];
    char padCC[0x3E4 - 0xCC];
    MotionChannel crews[6][6];
    MotionSlot slots[6];
    Team teams[6];
    char pad7C5C[0x90F8 - 0x7C5C];
    f32 eye[6][3];
    char pad9140[0x9290 - 0x9140];
    s32 flag[6];
    char pad92A8[0x9670 - 0x92A8];
    s32 phase;
    s32 unk9674;
    s32 viewTeam;
    s32 unk967C[2];
    s32 mode[6];
    s32 prevMode[6];
    char pad96B4[0x96D0 - 0x96B4];
    s32 frame;
    char pad96D4[0x98B8 - 0x96D4];
    Latch lowered[6];
    Sound sound;
};
struct Race { char pad[0xF8A0]; s32 carCount; };

extern "C" s32 Pitmen__isValid(Pitmen *);
extern "C" s32 func_0034C750(Race *);
extern "C" void *func_0034C190(Race *, s32);
extern "C" f32 func_003448B8(void *, f32);
extern "C" f32 func_00344798(void *, f32);
extern "C" f32 func_00344828(void *, f32);
extern "C" f32 func_003447F8(void *, f32);
extern "C" void func_0057D8A0(f32, f32 *, f32 *);
extern "C" s32 func_003C9F38(void *);
extern "C" void func_003D3040(Pitmen *, s32);
extern "C" void func_003CD430(Pitmen *, s32, Race *);
extern "C" void func_003D0D88(Pitmen *, s32, Race *);
extern "C" void Pitmen__update(Pitmen *, s32, Race *, f32);
extern "C" void RaceSoundPlay(Sound *, s32, s32, f32, f32);
extern "C" void RaceSoundStop(Sound *, s32);
extern "C" void func_003CF570(Pitmen *, Race *, f32);
extern "C" f32 func_003F3708(void *);
extern "C" f32 func_003F3720(void *);
extern "C" f32 func_003F3738(void *);
extern "C" s32 Pitmen__is_tireman(s32);
extern "C" void func_003CAFE0(MotionChannel *);
extern "C" s32 func_003D34D8(Rect *, Sphere *);

static inline s32 numSlot() { return 6; }

static inline void add(f32 &v, f32 d) { v += d; }

/* Moves p by off, takes it through pit space into car space and centres the sphere on it. */
static inline void step(Vec2 &p, const Vec2 &off, Rect &rect, Sphere &sphere, f32 radius,
                        const Mat23 *worldToPit, const Mat23 *worldToCar) {
    add(p.x, off.x);
    add(p.y, off.y);
    sphere.radius = radius;
    worldToPit->transform(rect.point, p.x, p.y);
    worldToCar->transform(p, rect.point);
    sphere.center.set(p.X(), p.Y());
}

/*
 * Per-frame update of the pit crews (inferred from the code).
 *
 * Rebuilds each car's car-to-world and world-to-car transforms, tracks the
 * pit mode of each car and resets the crew when it changes, then updates each
 * team. Stops the jack sound when no car is being lowered and plays it when a
 * car starts to be. Last, for each car in state 8 that is near its pit height,
 * tests a sphere pushed out from each of the first five crew members against
 * the car's rectangle; on a hit the member is moved out of the car.
 */
extern "C" void func_003D03E0(Pitmen *self, Race *race, f32 dt) {
    f32 s, c;
    s32 i;
    if (!Pitmen__isValid(self)) return;
    if (!func_0034C750(race)) return;
    s32 n = race->carCount;
    self->phase ^= 1;
    self->frame += 1;
    for (i = 0; i < n; i++) {
        void *car = func_0034C190(race, i);
        Mat23 &cw = self->teams[i].carToWorld;
        Mat23 &wc = self->teams[i].worldToCar;
        func_0057D8A0(func_003448B8(car, 0.0f), &s, &c);
        cw.m[0][0] = c;
        cw.m[0][1] = s;
        cw.m[1][0] = -s;
        cw.m[1][1] = c;
        f32 x = func_00344798(car, 0.0f);
        f32 y = func_00344828(car, 0.0f);
        cw.m[0][2] = x;
        cw.m[1][2] = y;
        wc.m[0][0] = cw.m[0][0];
        wc.m[0][1] = cw.m[1][0];
        wc.m[0][2] = -cw.m[0][0] * x - cw.m[1][0] * y;
        wc.m[1][0] = cw.m[0][1];
        wc.m[1][1] = cw.m[1][1];
        wc.m[1][2] = -cw.m[0][1] * x - cw.m[1][1] * y;
    }
    for (i = 0; i < n; i++) {
        void *car = func_0034C190(race, i);
        self->prevMode[i] = self->mode[i];
        self->mode[i] = func_003C9F38(car);
        if (self->mode[i] != self->prevMode[i]) {
            func_003D3040(self, i);
            if (self->mode[i] != self->prevMode[i] + 1 && self->mode[i] != 0) {
                func_003CD430(self, i, race);
            }
        }
        if (self->mode[i] == 1) {
            self->flag[i] = 1;
        } else if (self->mode[i] == 0) {
            self->flag[i] = 0;
        }
    }
    for (i = 0; i < numSlot(); i++) {
        if ((i & 1) == self->phase) {
            self->slots[i].dirty = 1;
        }
    }
    for (i = 0; i < n; i++) {
        func_003D0D88(self, i, race);
        Pitmen__update(self, i, race, dt);
    }
    s32 idle = 1;
    for (i = 0; i < n; i++) {
        if (self->lowered[i].now != 0) {
            idle = 0;
            break;
        }
    }
    if (idle) RaceSoundStop(&self->sound, 1);
    for (i = 0; i < n; i++) {
        if (self->lowered[i].now == self->lowered[i].prev) continue;
        if (self->lowered[i].now == 0) continue;
        RaceSoundPlay(&self->sound, 0x46, 0x40, 1.0f, 1.0f);
        break;
    }
    func_003CF570(self, race, dt);
    self->viewTeam = -1;
    Rect rect;
    for (i = 0; i < n; i++) {
        Mat23 *worldToPit = &self->teams[i].worldToPit;
        Mat23 *worldToCar = &self->teams[i].worldToCar;
        s32 state = self->state[i];
        void *car = func_0034C190(race, i);
        if (state != 8) continue;
        if (__builtin_fabsf(func_003447F8(car, 0.0f) - self->eye[i][1]) > 2.0f) continue;
        rect.set(-func_003F3738(car) * 0.5f, -func_003F3708(car), func_003F3738(car) * 0.5f, func_003F3720(car));
        for (s32 k = 0; k < 5; k++) {
            MotionChannel *chan = &self->crews[i][k];
            Vec3 *pos = &chan->pos;
            Vec2 p, off;
            off.set(0.0f, 0.0f);
            p.X() = pos->x;
            p.Y() = pos->z;
            Sphere sphere;
            func_0057D8A0(chan->angle, &c, &s);
            f32 radius, push;
            if (Pitmen__is_tireman(k)) {
                radius = 0x1.999998p-3f;
                push = 0x1.333332p+0f;
            } else {
                radius = 0.25f;
                push = 0x1.8a3d70p-1f;
            }
            off.set(push * -c, push * -s);
            step(p, off, rect, sphere, radius, worldToPit, worldToCar);
            if (func_003D34D8(&rect, &sphere)) {
                self->teams[i].carToWorld.transform(rect.point, sphere.center);
                self->teams[i].pitToWorld.transform(p, rect.point);
                p -= off;
                pos->x = p.X();
                pos->z = p.Y();
                func_003CAFE0(&self->crews[i][k]);
            }
        }
    }
}
