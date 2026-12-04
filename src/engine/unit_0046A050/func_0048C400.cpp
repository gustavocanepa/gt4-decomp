/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef float f32;
static inline f32 rsqrtf_(f32 a, f32 b) { f32 r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline f32 sqrtf_(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
struct Vec { f32 x, y, z; };
struct Quat { f32 x, y, z, w; };
extern "C" void func_0048ABF0(Quat *, const Vec *, f32) throw();
extern "C" void func_0048C188(Vec *, const Vec *, const Vec *) throw();
extern "C" f32 func_0059D2A0(f32);
static inline const float &elem(const Vec *p, const int &i) { return *(const float *)((const char *)p+i); }
static inline void cross(Vec *o, const Vec *a, const Vec *b) {
 float x=elem(a,4)*b->z-elem(a,8)*b->y;
 float y=elem(a,8)*b->x-a->x*b->z;
 float z=a->x*b->y-elem(a,4)*b->x;
 o->x=x; o->y=y; o->z=z;
}
static inline float dot(const Vec *a, const Vec *b) { return a->x*b->x+a->y*b->y+a->z*b->z; }
static inline void normalize(Vec &v) {
 float r = rsqrtf_(1.0f, v.x * v.x + v.y * v.y + v.z * v.z);
 v.x *= r; v.y *= r; v.z *= r;
}
static inline float maxOf(const float &a, const float &b) { return a < b ? b : a; }
extern "C" void func_0048C400(Quat *out, const Vec *a, const Vec *b, float t) {
 Vec sp;
 cross(&sp, a, b);
 float len = sqrtf_(sp.x * sp.x + sp.y * sp.y + sp.z * sp.z);
 float d = dot(a, b);
 if (len != 0.0f) {
  float ang = func_0059D2A0(len);
  if (d < 0.0f) ang = 0x1.921fb4p+1f - ang;
  ang *= t;
  normalize(sp);
  func_0048ABF0(out, &sp, ang);
 } else if (d < 0.0f) {
  Vec fb;
  Vec *fp = &fb;
  fp->x = 1.0f;
  fb.y = 0.0f;
  fb.z = 0.0f;
  func_0048C188(&sp, b, fp);
  normalize(sp);
  float ang = maxOf(0x1.921fb4p+1f, 0.0f) * t;
  func_0048ABF0(out, &sp, ang);
 } else {
  out->x = 0.0f; out->y = 0.0f; out->z = 0.0f; out->w = 1.0f;
 }
}
