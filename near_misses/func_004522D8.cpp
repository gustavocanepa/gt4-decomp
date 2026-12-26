/* compiler: ee-gcc2.96-nsa-as2004 */
/* NOT MATCHING: 13 of 54 instructions differ. Not part of the build. */
/* Projects a wheel's point to the screen, records its new screen position and returns
 * exp(-20 * distance moved since the last call); func_00451AB0 multiplies the wheel's weight by it. */
typedef float f32;
typedef unsigned int u32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vec3 { f32 x, y, z; };
/* A packed 12-byte (x, y, z) point: x and y as one doubleword, z after it. */
struct PackedVec3 { u64 xy; u32 z; } __attribute__((packed));

/* One wheel's state; func_004514A0 and func_00451518 fill in the other fields. */
struct Wheel {
    Vec3 position;
    Vec3 unk0C;
    char pad18[8];
    f32 unk20;
    f32 weight;
    f32 unk28;
    char pad2C[4];
    f32 screenX, screenY;
};

struct Owner {
    char pad0[0x94];
    Wheel wheels[4];
};

/* $vfN.xyz = *(p). */
#define VU_SET_VEC3(n, p) do { u128 _v; __asm__ volatile("vnop"); __asm__("pcpyld %0, %1, %2" : "=r"(_v) : "r"(((const PackedVec3 *)(p))->z), "r"(((const PackedVec3 *)(p))->xy)); __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(_v)); } while (0)
/* *(p) = $vfN.xyz, stored as an unaligned doubleword and word. */
#define VU_READ_VEC3(n, p) do { u64 _lo; u32 _hi; __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(_lo)); __asm__("pcpyud %0, %1, %1" : "=r"(_hi) : "r"(_lo)); __asm__ volatile("usd %1, %0" : "=m"(*(u64 *)&(p)->x) : "r"(_lo)); __asm__ volatile("usw %1, %0" : "=m"(*(u32 *)&(p)->z) : "r"(_hi)); } while (0)

static inline f32 sqrt_s(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }

extern "C" void func_0049E3E0(void);
extern "C" f32 func_0057D488(f32 x);

extern "C" f32 func_004522D8(Owner *self, const Vec3 *point, int index) {
    Vec3 screen;
    Wheel &wheel = self->wheels[index];

    func_0049E3E0();
    VU_SET_VEC3(1, point);
    __asm__ volatile("vmulax.xyzw ACC, $vf24, $vf1x");
    __asm__ volatile("vmadday.xyzw ACC, $vf25, $vf1y");
    __asm__ volatile("vmaddaz.xyzw ACC, $vf26, $vf1z");
    __asm__ volatile("vmaddw.xyzw $vf1, $vf27, $vf0w");
    __asm__ volatile("vdiv Q, $vf0w, $vf1w");
    __asm__ volatile("vmini.xyzw $vf1, $vf1, $vf22");
    __asm__ volatile("vwaitq");
    __asm__ volatile("vmulq.xyzw $vf1, $vf1, Q");
    VU_READ_VEC3(1, &screen);

    f32 dx = screen.x - wheel.screenX;
    f32 dy = screen.y - wheel.screenY;
    wheel.screenX = screen.x;
    wheel.screenY = screen.y;
    return func_0057D488(sqrt_s(dx * dx + dy * dy) * -20.0f);
}
