/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 10 of 46 instructions differ (the draft is 45 long, one short). Not part of the build.
 * (match.py check prints 9 of 45: it cuts the original to the length of a draft that ends in jr $ra.) */
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));
struct Cubic {
 union {u128 bits; struct {f32 x,y,z,w;};};
 Cubic() {}
 Cubic(const Cubic &v) {bits=v.bits;}
 Cubic &operator=(const Cubic &v) {bits=v.bits;return *this;}
};
union FI { f32 f; int i; };
struct Out {
 f32 v[4];
 void set(f32 s) { v[0]=s; v[1]=s; v[2]=s; v[3]=s; }
 
};
struct Curve;
extern "C" {
Cubic func_00421B48(const Curve *, f32);
Cubic func_00421BB8(const Cubic *, f32);
void func_004216A8(Out *, const Cubic *);
f32 func_00421BF8(const Curve *);
}

extern "C" void func_00421828(Out *out, const Curve *in, f32 t0, f32 t1) {
 if (t1 != t0) {
  Cubic c = func_00421B48(in, t0);
  c = func_00421BB8(&c, 1.0f / (t1 - t0));
  func_004216A8(out, &c);
 } else {
  out->set(func_00421BF8(in));
 }
}
