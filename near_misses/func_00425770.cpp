/* compiler: ee-gcc2.96-nosched1 */
/* NOT MATCHING: 9 of 31 instructions differ. Not part of the build. */
/* Rotates in's x/y by *angle about z (z copied): sincos via func_0057D8A0 into a stack pair, then
 * out = (x*c - y*s, x*s + y*c, z).
 * With the first scheduling pass off and the four products as named temporaries in retail's order
 * (x*c, y*c, x*s, y*s), every instruction is in retail's order. Left (9 rows): register choice only;
 * retail has x in $f0, c in $f2 and z in $f4, here x is in $f2, c in $f4 and z in $f0. */
struct Vec3 { float x, y, z; };
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }

extern "C" void func_00425770(Vec3 *out, const float *angle, const Vec3 *in)
{
    float sc[4];
    float a = *angle;
    sincos(a, &sc[0], &sc[1]);
    float c = sc[1], s = sc[0];
    float x = in->x, y = in->y;
    float xc = x * c, yc = y * c, xs = x * s, ys = y * s;
    out->z = in->z;
    out->x = xc - ys;
    out->y = xs + yc;

}
