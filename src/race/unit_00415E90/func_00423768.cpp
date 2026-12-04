/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));
#define PI 0x1.921fb4p+1f
struct V {
 union {u128 bits; struct {f32 x,y,z,w;};};
 V() {}
 V(const f32 &a, const f32 &b, const f32 &c) { x = a; y = b; z = c; }
 V(const V &v) {bits=v.bits;}
 V &operator=(const V &v) {bits=v.bits;return *this;}
 V &operator*=(f32 f) {x*=f;y*=f;z*=f;return *this;}
 f32 squared() const {return x*x+y*y+z*z;}
};
struct Angle {
 f32 a;
 Angle() {}
 Angle(f32 v) : a(v) {}
 Angle(const Angle &o) : a(o.a) {}
 Angle &operator=(const Angle &o) { a = o.a; return *this; }
 Angle operator-() const { return Angle(-a); }
 void set(f32 v) { a = v; }
};
extern "C" {
Angle func_00423988(const V *, const V *, const V *);
Angle func_00423450(const V *, const V *);
}
extern V D_00622B20, D_00622B10;
static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline V normalized(const V &v) { V r(v); r *= rsqrt(r.squared()); return r; }
static inline f32 maxOf(const f32 &a, const f32 &b) { return a < b ? b : a; }
static inline void setBoth(Angle *y, Angle *p, f32 a, f32 b) { f32 lim = maxOf(PI, 0.0f); y->set(lim * a); p->set(lim * b); }
extern "C" void func_00423768(const V *v, Angle *yaw, Angle *pitch) {
 if (v->x == 0.0f && v->z == 0.0f) {
  setBoth(yaw, pitch, 0.0f, 0.5f);
 } else {
  V dir(v->x, 0.0f, v->z);
  dir = normalized(dir);
  *yaw = func_00423988(&D_00622B20, &dir, &D_00622B10);
  *pitch = func_00423450(&dir, v);
 }
 if (0.0f < v->y) *pitch = -*pitch;
}
