/* compiler: ee-gcc2.96-nsa-as2004 */
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;
struct Vec3 { f32 x, y, z; };
struct VEntry { s16 delta; s16 index; Vec3 (*fn)(void *self, f32 t); };
struct Obj { VEntry *vtbl; };
struct RaceCarModel { Obj *obj; };
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" void func_004A7454(void);
extern "C" void func_004596A8(Obj *o, f32 t);
extern "C" void func_0049AA80(f32, f32, f32, f32, f32, f32);

/* *(p) = $vfN.xyz, stored as an unaligned doubleword and word (the VU0 read macro of func_003D51B0,
   for three components). */
#define VU_READ_VEC3(n, p) do { u64 _lo; u32 _hi; __asm__ volatile("vnop"); __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(_lo)); __asm__("pcpyud %0, %1, %1" : "=r"(_hi) : "r"(_lo)); __asm__ volatile("usd %1, %0" : "=m"(*(u64 *)&(p)->x) : "r"(_lo)); __asm__ volatile("usw %1, %0" : "=m"(*(u32 *)&(p)->z) : "r"(_hi)); } while (0)

static inline void reflect(const Vec3 &p, const Vec3 &n) {
    func_0049AA80(p.x, p.y, p.z, n.x, n.y, n.z);
}

/* Applies the reflection across the plane through the model's point at t whose normal is the
   matrix row vf29 (func_0049AA80 builds the reflection matrix from the point and the normal). */
extern "C" void RaceCarModel__virtual_34(RaceCarModel *self, f32 t) {
    Obj *obj;
    VEntry *e;
    Vec3 n;
    func_004A53F8();
    func_004A7454();
    func_004596A8(self->obj, t);
    VU_READ_VEC3(29, &n);
    func_004A5400();

    obj = self->obj;
    e = &obj->vtbl[8];
    Vec3 p = e->fn((char *)obj + e->delta, t);
    reflect(p, n);
}
