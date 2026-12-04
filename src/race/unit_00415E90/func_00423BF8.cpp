/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));
#define PI 0x1.921fb4p+1f
struct V {
 union {u128 bits; struct {f32 x,y,z,w;};};
 V() {}
 V(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
 V(const V &v) {bits=v.bits;}
 V &operator=(const V &v) {bits=v.bits;return *this;}
 V &operator*=(f32 f) {x*=f;y*=f;z*=f;return *this;}
 f32 squared() const {return x*x+y*y+z*z;}
 const f32 &operator[](int n) const { return *(const f32 *)((const char *)this + n * 4); }
};
struct Angle {
 f32 a;
 Angle(const f32 &v) : a(v) {}
 Angle(const Angle &o) : a(o.a) {}
};
extern "C" {
void func_0048D4C0(V *, const V *, const V *);
void func_00487830(V *, const V *, f32);
V Numerical_Math__Quaternion__rotate(const V *, const V *);
f32 func_0059D2A0(f32);
}
static inline f32 maxf(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 sqrtf_(f32 x) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x)); return r; }
static inline f32 clampf(const f32 &v, f32 lo, f32 hi) { return minf(maxf(v, lo), hi); }
static inline f32 asinf_(f32 s) { return func_0059D2A0(clampf(s, -1.0f, 1.0f)); }
static inline V scaled(const V &v, f32 f) { V r(v); r *= f; return r; }
static inline V cross(const V *a, const V *b) { V r; func_0048D4C0(&r, a, b); return r; }
static inline f32 dot(const V &a, const V &b) { f32 bx=b.x,ax=a.x,by=b.y,ay=a.y,bz=b.z,az=a.z; return ax*bx+ay*by+az*bz; }
static inline void setRot(V *q, const V &axis, const Angle &a) { func_00487830(q, &axis, a.a); }
extern "C" void func_00423BF8(V *out, const V *from, const V *to, f32 t, const V *hint) {
 f32 angle;
 V axis = cross(from, to);
 f32 len = sqrtf_(axis.squared());
 if (len <= 0x1.0624dcp-10f) {
  if (0.0f < dot(*from, *to)) {
   *out = *from;
   return;
  }
  if (hint) axis = *hint;
  else axis = V(-(*from)[1], (*from)[0], 0.0f);
  angle = PI * t;
 } else {
  axis = scaled(axis, 1.0f / len);
  angle = asinf_(len) * t;
 }
 V q;
 setRot(&q, axis, Angle(angle));
 *out = Numerical_Math__Quaternion__rotate(&q, from);
}
