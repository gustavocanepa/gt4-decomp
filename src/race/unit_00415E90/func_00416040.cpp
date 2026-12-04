/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));
struct V {
    f32 x, y, z, w;
    V() {}
    V(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    V(const V &v) { *(u128 *)this = *(const u128 *)&v; }
    V &operator=(const V &v) { *(u128 *)this = *(const u128 *)&v; return *this; }
} __attribute__((aligned(16)));
struct Angle { f32 x; Angle(f32 a) : x(a) {} Angle(const Angle &a) : x(a.x) {} };
struct S;
struct Obj { int side; char pad[0x70]; int mode; };
extern "C" void func_0057D8A0(f32, f32 *, f32 *);
extern "C" V func_00415148(S *, const Angle &, f32, f32) throw();
extern "C" V func_004150A0(S *, f32, f32, int) throw();
static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
struct LinearMap {
    f32 scale, offset;
    LinearMap(f32 s, f32 o) : scale(s), offset(o) {}
    f32 operator()(f32 v) const { return v * scale + offset; }
};
static inline f32 clampMap(const LinearMap &m, f32 v, f32 lo, f32 hi) { return clampf(m(v), lo, hi); }
extern "C" void func_00416040(Obj *o, V *forward, V *up, Angle a, S *path) {
    switch (o->mode) {
    case 1:
        *forward = func_00415148(path, Angle(0.0f), o->side == 0 ? -1.0f : 1.0f, 0.0f);
        *up = V(0.0f, 1.0f, 0.0f);
        break;
    case 2:
        *forward = V(0.0f, -1.0f, 0.0f);
        *up = func_00415148(path, Angle(0.0f), o->side == 0 ? -1.0f : 1.0f, 0.0f);
        break;
    default: {
        f32 x = a.x;
        f32 s, c;
        if (o->side == 0 && -0x1.921fb4p-1f < x) {
            x += clampMap(LinearMap(0x1.c71c6cp-4f, 0x1.65717ep-4f), x, 0.0f, 0x1.657182p-4f);
        } else if (o->side == 1 && x < 0x1.921fb4p-1f) {
            x += clampMap(LinearMap(0x1.c71c6cp-4f, -0x1.65717ep-4f), x, -0x1.657182p-4f, 0.0f);
        }
        func_0057D8A0(x, &s, &c);
        *forward = func_004150A0(path, s, c, o->side);
        *up = func_00415148(path, Angle(0.0f), s, c);
        break;
    }
    }
}
