/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * func_00403260 (race unit 0x3F7150, inferred): per-frame update of the driver animation. Binds the
 * posture handles (pose at +0x160, previous pose at +0x260, state, frame at +0x40) and builds the
 * update context (func_0040D0A0); on the first frame it resets the posture (func_00402320). Then,
 * depending on the driver model's flags and the shifter kind (func_00402270: 3/4/5 = special arm
 * layouts), it steps the head, steering, arm, body and sway controllers, advances the per-driver
 * random seed kept in the state handle and stores the seat position/velocity/acceleration back
 * into the frame handle.
 */
#include "race/geometry_info.h"
#include "types.h"
#include "race/driver_animation.h"

struct V { f32 x, y, z, w; } __attribute__((aligned(16)));
struct State;
struct Car;
struct Data { char pad[0x6A]; u16 type; };
struct Local;
struct Local { char pad[0x20]; Local(void *car, s32 index) __asm__("func_0038DB30"); bool valid() { return func_0038DC18(this) != 0; } };

/* the per-frame context of the driver update (built by func_0040D0A0) */
struct Context {
    char **pose, **prev, **frame;
    State *state;
    Shifter *shift;
    Local *local;
    void *car;
    s32 pad1C;
    V q, inv, v40, v50, v60, v70, v80, v90, a0, b0, c0, d0, e0, f0, v100;
    f32 dt, idt, avg;
    s32 flag, ready;
    s32 isLeft() const { return flag; }
    Context(Car *car, char **pose, char **prev, char **frame, State *state, Shifter *shift, Local *local, s32 flag)
        __asm__("func_0040D0A0");
};


extern "C" {
void *DRIVERSUPPORT_NAME__GetMotoristDynamicParameter(void);
void func_00402320(char *, char *, s32) throw();
s32 func_00402270(void *, int *);
float *func_00407208(float *, const float *);
u32 *func_00385FA0(void *);
s32 *func_00385FB0(void *);
f32 *func_003861F8(void *);
f32 *func_00386338(void *);
f32 func_00403F90(Context *, s32);
f32 *func_00385BA8(void *);
f32 *func_00385BB8(void *);
f32 *func_00385BC8(void *);
f32 *func_00385B28(void *);
f32 *func_00385B38(void *);
void func_0040DDC0(Context *, s32, u32 *);
s32 func_004043C8(Context *, f32, f32);
s32 func_00404890(Context *, f32);
void func_004051E0(Context *);
void func_00412C78(Context *);
void func_00413FC8(Context *);
void func_00414130(Context *);
void func_00411FB0(Context *);
void func_00414578(Context *);
s32 CarGeometry__IsFixedFoot(void *);
s32 CarGeometry__IsFixedHandle(void *);
void func_00405470(Context *);
void func_00405668(Context *);
void func_00405800(Context *);
void func_00405C68(Context *, s32, u32 *);
void func_004060A8(Context *, u32 *);
f32 *func_00386468(void *, s32);
u8 func_00385EE0(Driver *);
u8 func_00385EE8(Driver *);
void func_003860B0(void *, int, int);
void func_00410B70(Context *, s32, f32, f32, f32);
void func_00410880(Context *, s32, f32, f32, f32);
void func_00410630(Context *, f32, f32, f32);
void func_00410E60(Context *, s32, f32, f32, f32);
void func_00411150(Context *, s32);
void func_004065B8(Context *);
void func_00406388(Context *);
void func_00406C30(Context *);
void func_004053A8(Context *);
void func_00411570(Context *);
void func_004113B8(Context *);
void func_00406650(Context *);
f32 *func_00386398(void *);
f32 *func_00386308(void *);
f32 *func_00386318(void *);
f32 *func_00386328(void *);
f32 *func_003862D8(void *);
f32 *func_003862E8(void *);
f32 *func_003862F8(void *);
f32 *func_003862A8(void *);
f32 *func_003862B8(void *);
f32 *func_003862C8(void *);
}

/* the posture handles: each holds the address of one block of the driver */
struct Pose { char *h; Pose(char *p) __asm__("func_00385470"); };
struct Frame { char *h; Frame(char *p) __asm__("func_00386148"); };
struct State {
    Driver *h;
    State(Driver *d) __asm__("func_00385EC8");
};

/* the current shift phase of one hand (inferred): 0 = byte +0x30, 1 = byte +0x31 of the state block.
 * func_003860B0 stores the matching previous value at +0x32/+0x33 with the same index. */
static inline u8 shiftPhase(const State &state, s32 hand)
{
    if (hand == 0) return func_00385EE0(state.h);
    return func_00385EE8(state.h);
}
/* the driver's linear congruential random generator */
struct Random {
    u32 seed;
    Random(u32 s) : seed(s) {}
    u32 next() { seed = (u32)((u64)seed * 0x0900D309 + 1); return seed; }
};

static inline f32 absf(f32 x) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" void func_00403260(Driver *self, Car *car)
{
    char *params;
    char *last;
    s32 drive, arms, body, hit, special, hit2, is3, is4, is5, any;
    if (!DRIVERSUPPORT_NAME__GetMotoristDynamicParameter()) return;
    params = self->params;
    Pose pose(params);
    last = self->prev;
    Pose prev(last);
    State state(self);
    Frame frame(self->frame);
    Shifter shift((int *)((char *)car + 0x1080));
    Local local(car, self->index);
    Context ctx(car, &pose.h, &prev.h, &frame.h, &state, &shift, &local, self->index != 0);
    if (!self->ready) {
        if (!local.valid()) return;
        func_00402320((char *)self, (char *)car, self->seat);
        self->ready = 1;
    }
    drive = 1;
    arms = 1;
    body = 1;
    hit = 0;
    CarGeometryInfo *info = func_0038DC18(&local);
    special = info->kind;
    s32 type = func_00459178(info);
    if (!special) return;
    if (type == 2) {
        arms = 0;
        hit = 1;
    } else if (type == 1) {
        drive = 0;
        arms = 0;
        body = 0;
    }
    if (ctx.isLeft()) {
        drive = 0;
        arms = 0;
    }
    hit2 = 0;
    any = 0;
    s32 kind = func_00402270(ctx.local, ctx.shift->a);
    is3 = kind == 3;
    is4 = kind == 4;
    is5 = kind == 5;
    if (is3 || is4 || is5) any = 1;
    s32 hands = 1;
    if (((Data *)info->payload)->type == 1 || is4 || is5) hands = 0;
    f32 dt = ctx.dt;
    func_00407208((float *)last, (const float *)params);
    Random rnd = *func_00385FA0(&state);
    s32 busy = *func_00385FB0(&state);
    const V &pos = ctx.b0;
    const V &vel = ctx.c0;
    const V &acc = ctx.d0;
    if (busy == 1) {
        *func_003861F8(&frame.h) = 0.0f;
        *func_00386338(&frame.h) = pos.y;
    }
    f32 lean = func_00403F90(&ctx, hands);
    f32 steer = *func_00385BA8(&pose.h);
    s32 mode;
    if (kind == 1) mode = 2;
    else if (is3 || is4) mode = 1;
    else mode = self->seat == 1;
    func_0040DDC0(&ctx, mode, &rnd.seed);
    if (body) {
        f32 limit, rate;
        if (special == 1 || special == 2 || type == 2) {
            limit = 0x1.6571820p-4f;
            rate = 0x1.6571820p-6f;
        } else {
            limit = 0x1.0c1520p-2f;
            rate = 0x1.6571820p-5f;
        }
        hit2 = func_004043C8(&ctx, limit, rate) != 0;
    }
    if (body && func_00404890(&ctx, any ? 0x1.becde2p-2f : 0x1.1df468p-4f)) hit2 = 1;
    if (body) func_004051E0(&ctx);
    if (kind == 3) func_00412C78(&ctx);
    else if (kind == 4) func_00413FC8(&ctx);
    else if (kind == 5) func_00414130(&ctx);
    else if (drive) func_00411FB0(&ctx);
    else func_00414578(&ctx);
    if (arms && CarGeometry__IsFixedFoot(&local) != 1 && !any) func_00405470(&ctx);
    if (arms && CarGeometry__IsFixedHandle(&local) != 1 && !any) func_00405668(&ctx);
    if (arms && any) func_00405800(&ctx);
    if (body) {
        func_00405C68(&ctx, hit2, &rnd.seed);
        func_004060A8(&ctx, &rnd.seed);
    }
    if (drive) {
        f32 sway = *func_00386468(&frame.h, 0) * dt;
        func_003860B0(&state, 0, shiftPhase(state, 0));
        func_003860B0(&state, 1, shiftPhase(state, 1));
        if (is3) func_00410B70(&ctx, hands, steer, sway, lean);
        else if (is4) func_00410880(&ctx, hands, steer, sway, lean);
        else if (is5) func_00410630(&ctx, steer, sway, lean);
        else func_00410E60(&ctx, hands, steer, sway, lean);
        if (hands == 1 && !any) func_00411150(&ctx, 1);
    }
    if (any) func_004065B8(&ctx);
    else if (drive && CarGeometry__IsFixedHandle(&local) != 1) func_00406388(&ctx);
    else {
        *func_00385BB8(&pose.h) = 0x1.999998p-4f;
        *func_00385BC8(&pose.h) = 0x1.999998p-4f;
    }
    if (body) func_00406C30(&ctx);
    if (drive) func_004053A8(&ctx);
    if (*func_00386398(&frame.h) > 0.0f) *func_00386398(&frame.h) -= dt * 0.25f;
    if (absf(steer) > 0x1.41b2f4p-2f) *func_00386398(&frame.h) = 1.0f;
    if (drive && !hit) {
        if (is5) func_00411570(&ctx);
        else func_004113B8(&ctx);
    }
    if (any) func_00406650(&ctx);
    if (absf(ctx.avg) > 0x1.41b2f4p-2f) rnd.next();
    if (ctx.isLeft() && *func_00385B28(&pose.h) > 0.5f) rnd.next();
    if (!ctx.isLeft() && *func_00385B38(&pose.h) > 0.5f) rnd.next();
    *func_00385FA0(&state) = rnd.next();
    if (*func_00385FB0(&state) == 1) *func_00385FB0(&state) = 0;
    *func_00386308(&frame.h) = acc.x;
    *func_00386318(&frame.h) = acc.y;
    *func_00386328(&frame.h) = acc.z;
    *func_003862D8(&frame.h) = vel.x;
    *func_003862E8(&frame.h) = vel.y;
    *func_003862F8(&frame.h) = vel.z;
    *func_003862A8(&frame.h) = pos.x;
    *func_003862B8(&frame.h) = pos.y;
    *func_003862C8(&frame.h) = pos.z;
}
