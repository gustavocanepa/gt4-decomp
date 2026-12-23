/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
/* NOT MATCHING: 3 of 44 instructions differ. Not part of the build.
 * D119: the virtual call's result is bound to a const Vec3 & (the temporary stays in its stack slot
 * and the first argument loads from it) instead of the earlier single-use `Vec3 *pp = &p` alias;
 * a plain `Vec3 p` copy is 43 of 44. */
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;
struct Point { u64 xy; u32 z; } __attribute__((packed));
struct Vec3 { f32 x, y, z; };
struct Plane { f32 x, y, z, d; };
struct VEntry { s16 delta; s16 index; Vec3 (*fn)(void *self, f32 t); };
struct Obj { VEntry *vtbl; };
struct RaceCarModel { Obj *obj; };
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004596A8(Obj *o, f32 t);
extern "C" void func_0049AA80(f32, f32, f32, f32, f32, f32);

extern "C" void func_003905B0(RaceCarModel *self, f32 t) {
    Obj *obj;
    VEntry *e;
    Vec3 n;
        u64 lo; u32 hi;
    func_004A53F8();
    func_004A7454();
    func_004596A8(self->obj, t);
    __asm__ volatile("vnop");
    __asm__("qmfc2.ni %0, $vf29" : "=r"(lo));
    __asm__("pcpyud %0, %1, %1" : "=r"(hi) : "r"(lo));
    __asm__("usd %1, %0" : "=m"(*(u64 *)&n.x) : "r"(lo)); __asm__("usw %1, %0" : "=m"(*(u32 *)&n.z) : "r"(hi));
    func_004A5400();

    obj = self->obj;
    e = &obj->vtbl[8];
    const Vec3 &p = e->fn((char *)obj + e->delta, t);
    func_0049AA80(p.x, p.y, p.z, n.x, n.y, n.z);
}
