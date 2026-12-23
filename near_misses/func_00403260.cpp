/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 16 of 606 instructions differ. Not part of the build.
 * D129: the as-written draft matched only through single-use pointers pb/pa and a g alias; without
 * them (this file) it is 16 of 606. The const-reference stp() helper and the named bool ok stay
 * (accepted forms). Left: the previous-pose address (&hd.prev) and the kind == 3 flag swap $fp/$s7
 * (the shared constant 1 outranks is4), plus one scheduling pair after it. The shape notes below
 * describe the original as-written draft. */
/*
 * func_00403260 (race unit 0x3F7150, inferred): per-frame update of the driver animation. Binds the
 * posture handles (pose at +0x160, previous pose at +0x260, state, frame at +0x40) and builds the
 * update context (func_0040D0A0, the same Self layout as its source); on the first frame it resets
 * the posture (func_00402320). Then, depending on the driver model's flags and the shifter kind
 * (func_00402270: 3/4/5 = special arm layouts), it steps the head, steering, arm, body and sway
 * controllers, advances the per-driver random seed kept in the state handle and stores the seat
 * position/velocity/acceleration back into the frame handle.
 *
 * Shape notes: Context is a constructor (func_0040D0A0) like Local/Shifter; `Random rnd = ...`
 * copy-initialised (its self-copy before allocation decides rnd=s1, hands=s6). The four posture
 * handles are one struct (Hd); the drive block takes &hd.state through stp(), whose const-reference
 * parameter keeps the base out of cse1/gcse so it gets its own register (addiu s0,sp,0x18). The
 * early return tests a bool and func_00402320 is declared throw(), so the branch takes its delay
 * slot from the epilogue. pb/pa (pointers into ctx, each used once) count in the live ranges that
 * decide that is4 gets s7 and the shared constant 1 gets fp.
 */
typedef int s32;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

struct V { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Data { char pad[0x6A]; u16 type; };
struct Info { char pad0[2]; u8 special; char pad3[0x50 - 3]; Data *data; };
struct Shifter { s32 a; const s32 b; Shifter(s32 v) __asm__("func_00386660"); };
struct Local { char pad[0x20]; Local(void *car, s32 index) __asm__("func_0038DB30"); };

/* the per-frame context of the driver update (built by func_0040D0A0) */
struct Context {
    s32 *pose, *prev, *frame, *state;
    Shifter *shift;
    Local *local;
    void *car;
    s32 pad1C;
    V q, inv, v40, v50, v60, v70, v80, v90, a0, b0, c0, d0, e0, f0, v100;
    f32 dt, idt, avg;
    s32 flag, ready;
    s32 isLeft() const { return flag; }
    Context(char *car, s32 *pose, s32 *prev, s32 *frame, s32 *state, Shifter *shift, Local *local, s32 flag)
        __asm__("func_0040D0A0");
};

struct Driver {
    char pad0[0x40];
    char frame[0x120];
    char params[0x100];
    char prev[0x100];
    s32 index;
    s32 seat;
    s32 ready;
};

extern "C" {
s32 DRIVERSUPPORT_NAME__GetMotoristDynamicParameter(void);
void func_00385470(s32 *, char *);
void func_00385EC8(s32 *, Driver *);
void func_00386148(s32 *, char *);
Info *func_0038DC18(Local *);
void func_00402320(Driver *, char *, s32) throw();
s32 func_00459178(Info *);
s32 func_00402270(Local *, s32);
void func_00407208(char *, char *);
s32 *func_00385FA0(s32 *);
s32 *func_00385FB0(s32 *);
f32 *func_003861F8(s32 *);
f32 *func_00386338(s32 *);
f32 func_00403F90(Context *, s32);
f32 *func_00385BA8(s32 *);
f32 *func_00385BB8(s32 *);
f32 *func_00385BC8(s32 *);
f32 *func_00385B28(s32 *);
f32 *func_00385B38(s32 *);
void func_0040DDC0(Context *, s32, u32 *);
s32 func_004043C8(Context *, f32, f32);
s32 func_00404890(Context *, f32);
void func_004051E0(Context *);
void func_00412C78(Context *);
void func_00413FC8(Context *);
void func_00414130(Context *);
void func_00411FB0(Context *);
void func_00414578(Context *);
s32 CarGeometry__IsFixedFoot(Local *);
s32 CarGeometry__IsFixedHandle(Local *);
void func_00405470(Context *);
void func_00405668(Context *);
void func_00405800(Context *);
void func_00405C68(Context *, s32, u32 *);
void func_004060A8(Context *, u32 *);
f32 *func_00386468(s32 *, s32);
s32 func_00385EE0(s32);
s32 func_00385EE8(s32);
void func_003860B0(s32 *, s32, s32);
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
f32 *func_00386398(s32 *);
f32 *func_00386308(s32 *);
f32 *func_00386318(s32 *);
f32 *func_00386328(s32 *);
f32 *func_003862D8(s32 *);
f32 *func_003862E8(s32 *);
f32 *func_003862F8(s32 *);
f32 *func_003862A8(s32 *);
f32 *func_003862B8(s32 *);
f32 *func_003862C8(s32 *);
}

struct Hd {
    s32 pose, prev, state, frame;
};
static inline s32 *stp(Hd *const &h) { return &h->state; }
/* the driver's linear congruential random generator */
struct Random {
    u32 seed;
    Random(u32 s) : seed(s) {}
    u32 next() { seed = (u32)((u64)seed * 0x0900D309 + 1); return seed; }
};

static inline f32 absf(f32 x) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" void func_00403260(Driver *self, char *car)
{
    char *params;
    char *last;
    s32 drive, arms, body, hit, special, hit2, is3, is4, is5, any;
    if (!DRIVERSUPPORT_NAME__GetMotoristDynamicParameter()) return;
    params = self->params;
    Hd hd;
    func_00385470(&hd.pose, params);
    last = self->prev;
    func_00385470(&hd.prev, last);
    func_00385EC8(&hd.state, self);
    func_00386148(&hd.frame, self->frame);
    Shifter shift((s32)(car + 0x1080));
    Local local(car, self->index);
    Context ctx(car, &hd.pose, &hd.prev, &hd.frame, &hd.state, &shift, &local, self->index != 0);
    if (!self->ready) {
        bool ok = func_0038DC18(&local);
        if (!ok) return;
        func_00402320(self, car, self->seat);
        self->ready = 1;
    }
    drive = 1;
    Info *info = func_0038DC18(&local);
    arms = 1;
    special = info->special;
    s32 type = func_00459178(info);
    body = 1;
    hit = 0;
    if (!special) return;
    if (type == 2) {
        arms = 0;
        hit = 1;
    } else if (type == 1) {
        drive = 0;
        arms = 0;
        body = 0;
    }
    if (ctx.flag) {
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
    if (info->data->type == 1 || is4 || is5) hands = 0;
    f32 dt = ctx.dt;
    func_00407208(last, params);
    Random rnd = *func_00385FA0(&hd.state);
    s32 busy = *func_00385FB0(&hd.state);
    if (busy == 1) {
        *func_003861F8(&hd.frame) = 0.0f;
        *func_00386338(&hd.frame) = ctx.b0.y;
    }
    f32 lean = func_00403F90(&ctx, hands);
    f32 steer = *func_00385BA8(&hd.pose);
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
        f32 sway = *func_00386468(&hd.frame, 0) * dt;
        s32 v = func_00385EE0(hd.state);
        s32 *st = stp(&hd);
        func_003860B0(st, 0, v);
        func_003860B0(&hd.state, 1, func_00385EE8(*st));
        if (is3) func_00410B70(&ctx, hands, steer, sway, lean);
        else if (is4) func_00410880(&ctx, hands, steer, sway, lean);
        else if (is5) func_00410630(&ctx, steer, sway, lean);
        else func_00410E60(&ctx, hands, steer, sway, lean);
        if (hands == 1 && !any) func_00411150(&ctx, 1);
    }
    if (any) func_004065B8(&ctx);
    else if (drive && CarGeometry__IsFixedHandle(&local) != 1) func_00406388(&ctx);
    else {
        *func_00385BB8(&hd.pose) = 0x1.999998p-4f;
        *func_00385BC8(&hd.pose) = 0x1.999998p-4f;
    }
    if (body) func_00406C30(&ctx);
    if (drive) func_004053A8(&ctx);
    if (*func_00386398(&hd.frame) > 0.0f) *func_00386398(&hd.frame) -= dt * 0.25f;
    if (absf(steer) > 0x1.41b2f4p-2f) *func_00386398(&hd.frame) = 1.0f;
    if (drive && !hit) {
        if (is5) func_00411570(&ctx);
        else func_004113B8(&ctx);
    }
    if (any) func_00406650(&ctx);
    if (absf(ctx.avg) > 0x1.41b2f4p-2f) rnd.next();
    if (ctx.isLeft() && *func_00385B28(&hd.pose) > 0.5f) rnd.next();
    if (!ctx.isLeft() && *func_00385B38(&hd.pose) > 0.5f) rnd.next();
    *func_00385FA0(&hd.state) = rnd.next();
    if (*func_00385FB0(&hd.state) == 1) *func_00385FB0(&hd.state) = 0;
    *func_00386308(&hd.frame) = ctx.d0.x;
    *func_00386318(&hd.frame) = ctx.d0.y;
    *func_00386328(&hd.frame) = ctx.d0.z;
    *func_003862D8(&hd.frame) = ctx.c0.x;
    *func_003862E8(&hd.frame) = ctx.c0.y;
    *func_003862F8(&hd.frame) = ctx.c0.z;
    *func_003862A8(&hd.frame) = ctx.b0.x;
    *func_003862B8(&hd.frame) = ctx.b0.y;
    *func_003862C8(&hd.frame) = ctx.b0.z;
}
