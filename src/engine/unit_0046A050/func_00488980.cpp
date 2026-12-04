/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u128 __attribute__((mode(TI)));
#define PI 0x1.921fb4p+1f
struct V3 { float x, y, z, w; };
struct Quat {
 union { u128 q; float f[4]; };
 Quat() {}
 Quat(const Quat &o) { q = o.q; }
 Quat &operator=(const Quat &o) { q = o.q; return *this; }
};
extern "C" void func_00487830(Quat *out, const V3 *v, float angle) throw();
extern "C" void func_00488748(void *out, void *v, void *fb) throw();
extern "C" void func_0048D4C0(void *, V3 *, V3 *);
extern "C" float func_0059D2A0(float);
extern Quat D_00624960;
static inline float frsq(float a, float b) { float r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float fsqrt(float a) { float r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static inline float dot(const V3 *a, const V3 *b) {
 const float &x=b->x, &y=b->y, &z=b->z;
 float bx=x, ax=a->x;
 float by=y, ay=a->y;
 float bz=z, az=a->z;
 return ax*bx+ay*by+az*bz;
}
static inline void normalize(V3 &v) {
 float r = frsq(1.0f, v.x * v.x + v.y * v.y + v.z * v.z);
 v.x *= r;
 v.y *= r;
 v.z *= r;
}
static inline float maxOf(const float &a, const float &b) { return a < b ? b : a; }
extern "C" void func_00488980(Quat *out, V3 *a, V3 *b, float t) {
 V3 sp;
 func_0048D4C0(&sp, a, b);
 float len = fsqrt(sp.x * sp.x + sp.y * sp.y + sp.z * sp.z);
 float d = dot(a, b);
 if (len != 0.0f) {
  float ang = func_0059D2A0(len);
  if (d < 0.0f) ang = PI - ang;
  ang *= t;
  normalize(sp);
  func_00487830(out, &sp, ang);
 } else if (d < 0.0f) {
  V3 fb;
  V3 *fp = &fb;
  fp->x = 1.0f;
  fb.y = 0.0f;
  fb.z = 0.0f;
  func_00488748(&sp, b, fp);
  normalize(sp);
  float ang = maxOf(PI, 0.0f) * t;
  func_00487830(out, &sp, ang);
 } else {
  *out = Quat(D_00624960);
 }
}
