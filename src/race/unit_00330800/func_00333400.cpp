/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
typedef int s32;
inline void *operator new(unsigned int, void *p) { return p; }
struct Alloc { Alloc() throw() {} Alloc(const Alloc &) throw() {} ~Alloc() throw() {} };
struct VAllocBase { Alloc al; void **b, **c, **d; VAllocBase(const Alloc &a) : al(a), b(0), c(0), d(0) {} };
struct VBase : VAllocBase { VBase(const Alloc &a) : VAllocBase(a) {} };
struct V : VBase { explicit V(const Alloc &a = Alloc()) : VBase(a) {} };
struct V0 { s32 a, b, c, d; V0() : d(0), b(0), c(0) {} };
struct Base { s32 u0; Base() : u0(0) {} };
struct E { s32 h, a, b, c, d, e, f, g, k; f32 s; E() : a(0), b(0), c(0), d(0), e(0), f(1), g(1), k(3), s(1.0f) {} };
struct R { s32 v; };
extern "C" R stl__vector__insert_fill_003309F0(void *);
struct W { char pad[0x2C]; W() { stl__vector__insert_fill_003309F0(this); } };
struct Obj : Base {
    char p4[0x18];
    E e0;
    V v0;
    E e[3];
    W w;
    V v1, v2;
    s32 f118, f11C; f32 f120; s32 f124, f128, f12C; f32 f130; s32 f134; f32 f138; s32 f13C, f140; char p144[0x20]; s32 f164, f168;
    Obj() {
        f118 = 1; f11C = 0x5F; f120 = 1.0f; f124 = 0; f128 = 0; f12C = 0; f130 = 1.0f; f134 = 0; f138 = 5500.0f; f13C = 0; f140 = 0;
        f164 = 0; f168 = 0;
    }
};
void func_00333400(Obj *o) { new (o) Obj; }
