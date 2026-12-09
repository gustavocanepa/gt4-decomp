/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Sets up a camera view from an object's pose (sibling of func_0037B580: same kind() virtual call at vtable +0xB8,
 * holder call and flags word at +0x260). For kinds 0 and 0x19 it applies the shake/offset springs (func_00384BC8,
 * func_00384B28) and three clamped angle and offset triples through the func_004A7844/79xx matrix helpers, then
 * the yaw at +0x274; a 32-byte holder entry selected by kind supplies the base position. The pose's yaw/pitch/roll
 * (func_003448B8/344858/344888, adjusted per kind) are optionally mirrored (+180 degrees) when byte +0x26B or +0x269
 * is set, converted to degrees and stored at +0x34..+0x3C, the negated position at +0x28..+0x30, and the field of
 * view and flags byte are updated. 'zero' declared after the pose calls and 'deg' kept live across the rotation calls
 * reproduce the original's float register saves. */
#include "types.h"
#include "m2c_macros.h"

extern "C" f32 func_00344798(void *, f32);
extern "C" f32 func_003447F8(void *, f32);
extern "C" f32 func_00344828(void *, f32);
extern "C" f32 func_00344858(void *, f32);
extern "C" f32 func_00344888(void *, f32);
extern "C" f32 func_003448B8(void *, f32);
extern "C" f32 func_00345138(void *, f32);
extern "C" f32 func_00345168(void *, f32);
extern "C" f32 func_0034A760(void *, f32);
extern "C" f32 func_00384B28(void *);
extern "C" f32 func_00384BC8(void *);
extern "C" f32 func_00385408(void *);
extern "C" void func_004A7844(f32, f32, f32);
extern "C" void func_004A7988(f32);
extern "C" void func_004A79B0(f32);
extern "C" void func_004A79D8(f32);

struct VEntry { short delta; short index; int (*fn)(void *); };
struct PEntry { short delta; short index; void *(*fn)(void *); };
struct Obj { char pad[0xC]; float value; char pad2[0x260-0x10]; s64 flags; };
static inline int kind(char *o) {
    VEntry *e = (VEntry *)(*(char **)o + 0xB8);
    return e->fn(o + e->delta);
}

extern "C" void func_0037B020(char *self) {
    f32 extraYaw = 0.0f;
    void *sourceObj = M2C_FIELD(self, void **, 0x18C);
    char *owner = M2C_FIELD(sourceObj, char **, 0x2880);
    void *pose = M2C_FIELD(sourceObj, void **, 0x18);
    PEntry *he = (PEntry *)(M2C_FIELD(owner, char **, 8) + 0x50);
    char *holder = (char *)he->fn(owner + he->delta);
    f32 fov = M2C_FIELD(self, f32 *, 0x184);
    int k = kind(self);
    if (k == 0 || k == 0x19) {
        func_004A7988(func_00384BC8(self + 0x1DC) * 8.0f * M2C_FIELD(self, f32 *, 0x230));
        func_004A79B0(2.0f * func_00384BC8(self + 0x1D0) * M2C_FIELD(self, f32 *, 0x230));
        if (M2C_FIELD(self, u8 *, 0x265) != 0) {
            f32 t = func_00384B28(self + 0x1B8) * 0x1.cccccc0p-1f;
            func_004A79B0(func_00384B28(self + 0x1C4) * 0x1.333332p-2f);
            func_004A7988(t);
        }
        f32 a = func_00385408(self + 0x1E8);
        f32 b = func_00385408(self + 0x1F4);
        f32 c = func_00385408(self + 0x200);
        if (a <= -90.0f) a = -90.0f;
        if (a >= 90.0f) a = 90.0f;
        if (b <= -90.0f) b = -90.0f;
        if (b >= 90.0f) b = 90.0f;
        if (c <= -90.0f) c = -90.0f;
        if (c >= 90.0f) c = 90.0f;
        func_004A79D8(c);
        func_004A7988(a);
        func_004A79B0(b);
        a = func_00385408(self + 0x20C);
        b = func_00385408(self + 0x218);
        c = func_00385408(self + 0x224);
        if (a <= -0x1.333332p-1f) a = -0x1.333332p-1f;
        if (a >= 0x1.333332p-1f) a = 0x1.333332p-1f;
        if (b <= -0x1.999998p-4f) b = -0x1.999998p-4f;
        if (b >= 0x1.999998p-4f) b = 0x1.999998p-4f;
        if (c <= -0x1.333332p-2f) c = -0x1.333332p-2f;
        if (c >= 0x1.333332p-2f) c = 0x1.333332p-2f;
        func_004A7844(a, b, c);
    }
    int k2 = kind(self);
    if (k2 == 0 || k2 == 0x19) {
        func_004A79B0(M2C_FIELD(self, f32 *, 0x274));
        extraYaw = M2C_FIELD(self, f32 *, 0x274);
    }
    VEntry *ve = (VEntry *)(*(char **)self + 0xB8);
    int k3 = ve->fn(self + ve->delta);
    if (k3 == 0x19) k3 = 0;
    if (M2C_FIELD(holder, s32 *, 0x40) >= 3) {
        f32 *e = (f32 *)(M2C_FIELD(holder, char **, 0x44) + (k3 << 5));
        func_004A7844(e[0], e[1], e[2]);
        M2C_FIELD(self, f32 *, 0x40) = e[0];
        M2C_FIELD(self, f32 *, 0x44) = e[1];
        M2C_FIELD(self, f32 *, 0x48) = e[2];
    }
    f32 yaw = func_003448B8(pose, 0.0f);
    f32 pitch = func_00344858(pose, 0.0f);
    f32 roll = func_00344888(pose, 0.0f);
    f32 zero = 0.0f;
    int k4 = kind(self);
    if (k4 == 0 || k4 == 0x19) {
        if (k4 != 0) {
            func_004A79D8(-M2C_FIELD(self, f32 *, 0x190) * 15.0f);
        }
        pitch += func_0034A760(pose, zero);
    } else {
        yaw -= func_00345138(pose, zero);
        roll = zero;
        pitch -= func_00345168(pose, zero);
    }
    int mirror = 0;
    if (M2C_FIELD(self, u8 *, 0x26B) != 0 || M2C_FIELD(self, u8 *, 0x269) != 0) {
        mirror = 1;
    }
    if (mirror != 0) {
        pitch = -pitch;
        roll = -roll;
        yaw += 0x1.921fb4p+1f;
        extraYaw += 180.0f;
    }
    f32 deg = 0x1.ca5dc0p+5f;
    func_004A79D8(roll * deg + zero);
    func_004A7988(-pitch * deg);
    func_004A79B0(-yaw * deg);
    M2C_FIELD(self, f32 *, 0x34) = -yaw * deg;
    M2C_FIELD(self, f32 *, 0x38) = -pitch * deg;
    M2C_FIELD(self, f32 *, 0x3C) = roll * deg + zero;
    M2C_FIELD(self, f32 *, 0x28) = -func_00344798(pose, 0.0f);
    M2C_FIELD(self, f32 *, 0x2C) = -func_003447F8(pose, 0.0f);
    M2C_FIELD(self, f32 *, 0x30) = -func_00344828(pose, 0.0f);
    f32 px = -func_00344798(pose, 0.0f);
    f32 py = -func_003447F8(pose, 0.0f);
    func_004A7844(px, py, -func_00344828(pose, 0.0f));
    M2C_FIELD(self, f32 *, 0x278) = extraYaw;
    Obj *o = (Obj *)self;
    s64 mask = ~(0xFFLL << 48);
    o->flags &= mask;
    M2C_FIELD(self, f32 *, 8) = 100.0f;
    if (M2C_FIELD(self, u8 *, 0x267) != 0) {
        fov = M2C_FIELD(self, f32 *, 0x188);
        o->flags = (o->flags & mask) | (0x8000LL << 33);
    }
    o->value = fov;
}
