/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Driver posture from a given pose (inferred): the sibling of func_003B2708 that func_003B2568
 * calls when self->f7B4 is set. It hands the six pose values (a position and the d/e/-f Euler
 * angles) to func_003B2508, then, if the body accepted them, fills the reference frame from the
 * car's geometry (steps, seat, steering wheel, shift, fixed handles; the hand next to the shift
 * lever when the wheel is left of it), sets the up vector (identity or the pose rotation about
 * the self->f7C4.. origin), grips of 0.2 for both hands, and solves the posture with
 * func_00416FD8 for the seat position 5 below the seat. Returns 1 when a posture was computed.
 * Field meanings are inferred from use. */
typedef int s32;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec {
    union { u128 q; struct { f32 x, y, z, w; } f; };
    Vec() {}
    Vec(const Vec &v) { q = v.q; }
    Vec &operator=(const Vec &v) { q = v.q; return *this; }
    Vec(f32 x, f32 y, f32 z) { f.x = x; f.y = y; f.z = z; }
    Vec(f32 x, f32 y, f32 z, f32 w) { f.x = x; f.y = y; f.z = z; f.w = w; }
    void set(f32 x, f32 y, f32 z) { f.x = x; f.y = y; f.z = z; }
    void set(f32 x, f32 y, f32 z, f32 w) { f.x = x; f.y = y; f.z = z; f.w = w; }
} __attribute__((aligned(16)));

class CarGeometry {
public:
    virtual s32 GetNumCrew() const;
    virtual f32 GetSeatPosition_X(f32) const;
    virtual f32 GetSeatPosition_Y(f32) const;
    virtual f32 GetSeatPosition_Z(f32) const;
    virtual f32 GetOppositeSeatPosition_X(f32) const;
    virtual f32 GetOppositeSeatPosition_Y(f32) const;
    virtual f32 GetOppositeSeatPosition_Z(f32) const;
    virtual f32 GetStepPosition_X(s32, f32) const;
    virtual f32 GetStepPosition_Y(s32, f32) const;
    virtual f32 GetStepPosition_Z(s32, f32) const;
    virtual f32 GetSteeringWheelCenter_X(f32) const;
    virtual f32 GetSteeringWheelCenter_Y(f32) const;
    virtual f32 GetSteeringWheelCenter_Z(f32) const;
    virtual f32 GetSteeringWheelNormal_X(f32) const;
    virtual f32 GetSteeringWheelNormal_Y(f32) const;
    virtual f32 GetSteeringWheelNormal_Z(f32) const;
    virtual f32 GetSteeringWheelRadius() const;
    virtual f32 GetShiftPosition_X(f32) const;
    virtual f32 GetShiftPosition_Y(f32) const;
    virtual f32 GetShiftPosition_Z(f32) const;
    virtual f32 GetSideBrakePosition_X(f32) const;
    virtual f32 GetSideBrakePosition_Y(f32) const;
    virtual f32 GetSideBrakePosition_Z(f32) const;
    virtual s32 HasBackmirror() const;
    virtual f32 GetBackmirrorPosition_X(f32) const;
    virtual f32 GetBackmirrorPosition_Y(f32) const;
    virtual f32 GetBackmirrorPosition_Z(f32) const;
    virtual f32 GetChairAngle(f32) const;
    virtual f32 GetShiftBoundingBox_W(f32) const;
    virtual f32 GetShiftBoundingBox_H(f32) const;
    virtual f32 GetSideBrakeLength(f32) const;
    virtual f32 GetShiftLength(f32) const;
    virtual s32 IsManualShift() const;
    virtual f32 GetFixedLeftHandlePosition_X(f32) const;
    virtual f32 GetFixedLeftHandlePosition_Y(f32) const;
    virtual f32 GetFixedLeftHandlePosition_Z(f32) const;
    virtual f32 GetFixedRightHandlePosition_X(f32) const;
    virtual f32 GetFixedRightHandlePosition_Y(f32) const;
    virtual f32 GetFixedRightHandlePosition_Z(f32) const;
    virtual f32 GetFixedLeftHandleVector_X(f32) const;
    virtual f32 GetFixedLeftHandleVector_Y(f32) const;
    virtual f32 GetFixedLeftHandleVector_Z(f32) const;
    virtual f32 GetFixedRightHandleVector_X(f32) const;
    virtual f32 GetFixedRightHandleVector_Y(f32) const;
    virtual f32 GetFixedRightHandleVector_Z(f32) const;
    virtual s32 IsFixedHandle() const;
    virtual s32 IsFixedFoot() const;
    virtual s32 DoesLieOnBelly() const;
};

/* the posture block (func_00416B58 initialises it), 0x360 bytes */
struct Posture {
    f32 grip[2];            /* 0x00, indexed by hand */
    f32 f08, f0C;
    char pad10[0x50 - 0x10];
    f32 f50, f54;
    char pad58[0x5C - 0x58];
    f32 f5C;
    char pad60[0x64 - 0x60];
    f32 f64, f68, f6C;
    char pad70[0x74 - 0x70];
    f32 f74;
    char pad78[0x90 - 0x78];
    f32 v90[3];
    char pad9C[0xBC - 0x9C];
    s32 iBC, iC0;
    char padC4[0xC8 - 0xC4];
    s32 iC8, iCC;
    char padD0[0x200 - 0xD0];
    s32 i200;
    char pad204[0x210 - 0x204];
    f32 f210, f214, f218, f21C;
    f32 f220, f224, f228, f22C;
    f32 f230, f234;
    f32 f238, f23C, f240, f244;
    f32 f248, f24C;
    f32 f250[2], f258[2], f260[2];
    f32 f268, f26C, f270;
    char pad274[0x280 - 0x274];
    Vec v280, v290;
    char pad2A0[0x2A8 - 0x2A0];
    f32 f2A8, f2AC;
    char pad2B0[0x2C0 - 0x2B0];
    Vec v2C0;
    f32 f2D0;
    s32 i2D4, i2D8;
    char pad2DC[0x2E0 - 0x2DC];
    s32 i2E0, i2E4;
    char pad2E8[0x2F0 - 0x2E8];
    Vec v2F0, v300, v310;
    f32 f320, f324;
    char pad328[0x340 - 0x328];
    Vec v340;
    f32 f350;
    char pad354[0x360 - 0x354];
    Posture() __asm__("func_00416B58");
};

/* the reference frame (func_00415350 initialises it) */
struct Frame {
    f32 pos[3];
    char pad0C[4];
    Vec v10, v20, v30, v40, v50, v60, v70, v80, v90, vA0;
    char padB0[0xE0 - 0xB0];
    f32 radius;
    char padE4[0x120 - 0xE4];
    s32 hand;
    f32 chair, f128;
    f32 &Chair() { return chair; }
    void setUp(const Vec &v) { v10 = v; }
    void setPos(f32 x, f32 y, f32 z) { pos[0] = x; pos[1] = y; pos[2] = z; }
    char pad12C[0x130 - 0x12C];
    f32 f130;
    char pad134[0x140 - 0x134];
    Frame() __asm__("func_00415350");
};

struct Input { s32 mode; char pad[12]; Vec v; Input(s32 m, const Vec &d) : mode(m), v(d) {} };
struct Info;
struct Self {
    char pad0[0x690];
    f32 f690, f694;
    char pad698[0x6BC - 0x698];
    s32 busy;
    char pad6C0[0x7B4 - 0x6C0];
    s32 f7B4, f7B8;
    char pad7BC[0x7C0 - 0x7BC];
    s32 f7C0;
    f32 f7C4, f7C8, f7CC;
};

extern "C" {
void func_00416FD8(Posture *, void *, Frame *, Input *, void *);
void func_00415240(Frame *, Vec *);
void func_004152B0(Frame *, s32, Vec *);
Info *func_0038DC18(CarGeometry *);
s32 func_00459178(Info *);
void func_003B2508(Self *, f32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32);
void func_00488528(Vec *, f32, f32, f32);
void func_0048D530(Vec *, Vec *, Vec *);
}

static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clamp(f32 v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline void toModel(Vec &v, const f32 &x, const f32 &y, const f32 &z) { v.set(-x, y, -z); }
struct Scalar { f32 v, pad; Scalar(f32 f) : v(f) {} };
static inline f32 scalar(const Scalar &s) { return s.v; }
static inline f32 offsetAngle(const Scalar &base, f32 offset) { return scalar(base) + offset; }
static inline void limitAngle(Posture &p, f32 a) { if (!p.i2D8) { p.f268 = minf(maxf(a, p.f270), p.f26C); return; } p.f268 = a; }
static inline void solve(Posture &p, void *body, Frame &f, Input *in) { func_00416FD8(&p, body, &f, in, 0); }

static inline bool hasInfo(CarGeometry *g) { return func_0038DC18(g) != 0; }
static inline void mul(Vec &out, const Vec &a, const Vec &b) { Vec r; func_0048D530(&r, (Vec *)&a, (Vec *)&b); out = r; }
extern "C" s32 func_003B4040(Self *self, CarGeometry *geo, f32 x, f32 y, f32 z, f32 d, f32 e, f32 f, f32 t) {
    self->busy = 1;
    if (!hasInfo(geo)) {
        self->busy = 0;
        return 0;
    }
    if (func_00459178(func_0038DC18(geo)) == 0) self->busy = 0;
    Posture posture;
    char *body = (char *)self + 0x10;
    s32 shiftGrip = 0;
    Frame frame;
    s32 otherGrip = 1;
    func_003B2508(self, x, y, z, d, e, -f, 0.0f, 0.0f, 0.0f, 0, 3, 0);
    s32 state = *(s32 *)(body + 0x690);
    if (state == 3 || self->f7B8 != 1 || self->f7C0 > 0) return 0;
    Vec rot;
    {
        const Scalar &ax = Scalar(d);
        const Scalar &ay = Scalar(e);
        const Scalar &az = Scalar(-f);
        func_00488528(&rot, scalar(ax), scalar(ay), scalar(az));
        Vec p;
        Vec v;
        p.set(geo->GetStepPosition_X(0, t), geo->GetStepPosition_Y(0, t), geo->GetStepPosition_Z(0, t));
        toModel(v, p.f.x, p.f.y, p.f.z);
        frame.v20 = v;
    }
    {
        Vec p;
        Vec v;
        p.set(geo->GetStepPosition_X(1, t), geo->GetStepPosition_Y(1, t), geo->GetStepPosition_Z(1, t));
        toModel(v, p.f.x, p.f.y, p.f.z);
        frame.v30 = v;
        p.set(geo->GetSeatPosition_X(t), geo->GetSeatPosition_Y(t), geo->GetSeatPosition_Z(t));
        toModel(v, p.f.x, p.f.y, p.f.z);
        frame.v40 = v;
        p.set(geo->GetSteeringWheelCenter_X(t), geo->GetSteeringWheelCenter_Y(t), geo->GetSteeringWheelCenter_Z(t));
        toModel(v, p.f.x, p.f.y, p.f.z);
        frame.v50 = v;
        {
            p.set(geo->GetSteeringWheelNormal_X(t), geo->GetSteeringWheelNormal_Y(t), geo->GetSteeringWheelNormal_Z(t));
            toModel(v, p.f.x, p.f.y, p.f.z);
            Vec &normal = v;
            func_00415240(&frame, &normal);
        }
        p.set(geo->GetShiftPosition_X(t), geo->GetShiftPosition_Y(t), geo->GetShiftPosition_Z(t));
        toModel(v, p.f.x, p.f.y, p.f.z);
        frame.v60 = v;
        frame.radius = geo->GetSteeringWheelRadius();
        s32 shiftSide = 2;
        if (geo->IsFixedHandle()) {
            p.set(geo->GetFixedLeftHandlePosition_X(t), geo->GetFixedLeftHandlePosition_Y(t), geo->GetFixedLeftHandlePosition_Z(t));
            toModel(v, p.f.x, p.f.y, p.f.z);
            frame.v90 = v;
            p.set(geo->GetFixedRightHandlePosition_X(t), geo->GetFixedRightHandlePosition_Y(t), geo->GetFixedRightHandlePosition_Z(t));
            toModel(v, p.f.x, p.f.y, p.f.z);
            frame.vA0 = v;
            {
                p.set(geo->GetFixedLeftHandleVector_X(t), geo->GetFixedLeftHandleVector_Y(t), geo->GetFixedLeftHandleVector_Z(t));
                toModel(v, p.f.x, p.f.y, p.f.z);
                Vec &left = v;
                func_004152B0(&frame, 0, &left);
            }
            {
                p.set(geo->GetFixedRightHandleVector_X(t), geo->GetFixedRightHandleVector_Y(t), geo->GetFixedRightHandleVector_Z(t));
                toModel(v, p.f.x, p.f.y, p.f.z);
                Vec &right = v;
                func_004152B0(&frame, 1, &right);
            }
            frame.hand = 0;
        } else if (geo->GetSteeringWheelCenter_X(t) < geo->GetShiftPosition_X(t)) {
            frame.hand = shiftSide;
            shiftGrip = 1;
        } else {
            frame.hand = 1;
        }
        otherGrip = shiftGrip == 0;
        frame.f128 = 0x1.921fb4p+0f;
        frame.Chair() = geo->GetChairAngle(t);
        if (self->f7B4) {
            frame.setPos(0.0f, 0.0f, 0.0f);
            p.set(0.0f, 0.0f, 0.0f, 1.0f);
            Vec scratch; /* never used, but retail reserves its 16-byte slot here */
            mul(v, p, Vec(0.0f, 1.0f, 0.0f, 0.0f));
            frame.setUp(v);
        } else {
            frame.setPos(self->f7C4, self->f7C8, self->f7CC);
            v.set(0.0f, 1.0f, 0.0f, 0.0f);
            mul(p, rot, v);
            frame.setUp(p);
        }
    }
    f32 offset = 0.0f;
    posture.f21C = offset;
    f32 angle = offsetAngle(frame.Chair(), offset);
    limitAngle(posture, angle);
    f32 weight = 0.0f;
    posture.f210 = clamp(weight, 0.0f, 1.0f);
    Posture &pose = posture;
    pose.grip[shiftGrip] = clamp(0x1.999998p-3f, 0.0f, 1.0f);
    pose.grip[otherGrip] = clamp(0x1.999998p-3f, 0.0f, 1.0f);
    Input input(1, Vec(geo->GetSeatPosition_X(t), geo->GetSeatPosition_Y(t), geo->GetSeatPosition_Z(t) - 5.0f));
    solve(posture, body, frame, &input);
    self->f690 = 1.0f;
    self->f694 = 1.0f;
    *(f32 *)(body + 0x688) = 0.0f;
    *(f32 *)(body + 0x68C) = 0.0f;
    return 1;
}
