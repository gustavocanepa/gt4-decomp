/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));
struct V {
 union {u128 bits; struct {f32 x,y,z,w;};};
 V() {} V(const V &v) {bits=v.bits;}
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
 void set(f32 v) { a = v; }
 Angle &operator*=(f32 f) { a *= f; return *this; }
 Angle &operator+=(const Angle &o) { a += o.a; return *this; }
};
struct Self { f32 m0, m4; Angle m8; };
extern "C" {
V func_0041FB90(Self *);
V func_00421D88(const V *);
void func_00424140(V *, const V *, const V *);
Angle func_00423988(const V *, const V *, const V *);
}
static inline f32 maxf(const f32 &a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minf(const f32 &a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampf(const f32 &v, const f32 &lo, const f32 &hi) { return minf(maxf(v, lo), hi); }
static inline f32 rsqrt(f32 a) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(1.0f), "f"(a)); return r; }
static inline V scaled(const V &v, f32 f) { V r(v); r *= f; return r; }
static inline V projected(const V *a, const V *b) { V r; func_00424140(&r, a, b); return r; }
static inline f32 dot(const V &a, const V &b) { f32 bx=b.x,ax=a.x,by=b.y,ay=a.y,bz=b.z,az=a.z; return ax*bx+ay*by+az*bz; }
struct LinearMap {
 f32 scale, offset;
 LinearMap(f32 s, f32 o) : scale(s), offset(o) {}
 f32 operator()(f32 v) const { return v * scale + offset; }
};
static inline f32 maxv(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minv(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 maxr(f32 a, const f32 &b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 minr(f32 a, const f32 &b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 clampv(f32 v, f32 lo, f32 hi) { return minr(maxr(v, lo), hi); }
static inline f32 clampMap(const LinearMap &m, f32 v, f32 lo, f32 hi) { return clampv(m(v), lo, hi); }
static inline bool less(f32 a, f32 b) { return a < b; }
static inline f32 clamp3(f32 v, f32 lo, f32 hi) { return minv(maxv(v, lo), hi); }

extern "C" int func_0041FEA0(Self *self, const V *a, const V *b, f32 p1, f32 p2) {
 f32 t = clampMap(LinearMap(0x1.3ffffap+3f, 0x1.2ffffap+3f), dot(*a, *b), 0.0f, 1.0f);
 V inv = func_00421D88(&func_0041FB90(self));
 V d;
 func_00424140(&d, a, b);
 f32 s = d.squared();
 if (s != 0.0f) {
  d = scaled(d, rsqrt(s));
  self->m8 = func_00423988(&inv, &d, b);
  f32 x = self->m8.a;
  if (less(x, -0x1.2d97c6p+1f)) {
   self->m8.set(clampMap(LinearMap(0x1.0f9fdcp+1f, 0x1.7ffffep+2f), x, 0.0f, 1.0f) * -0x1.e28c6ep-2f);
  } else if (less(0x1.2d97c6p+1f, x)) {
   self->m8.set(clampMap(LinearMap(-0x1.0f9fdcp+1f, 0x1.7ffffep+2f), x, 0.0f, 1.0f) * 0x1.e28c6ep-2f);
  } else {
   self->m8.set(clamp3(x, -0x1.e28c6ep-2f, 0x1.e28c6ep-2f));
  }
 } else {
  self->m8.set(0.0f);
 }
 self->m8 *= t * p1;
 self->m8 += Angle(p2);
 return 1;
}
