typedef float f32;
struct Shape { f32 angle; char pad4[0x1C]; f32 z; char pad24[4]; f32 span; f32 scale; char pad30[0x1C]; f32 gain; };
extern "C" f32 func_0057D1F0(f32);
extern "C" f32 func_0057D2B8(f32);
#define K1 0x1.638e36p+0f
#define K2 0x1.1c71c6p-1f
#define K3 0x1.1c71c6p+0f
#define KZ 0x1.218778p+0f
#define KU 0x1.69e956p+1f
extern "C" f32 func_003522B0(Shape *self) {
    f32 zero = 0.0f;
    if (self->gain == zero) return zero;
    f32 z = self->z;
    f32 a = self->span - z;
    if (z < -K1 || K1 < z) return zero;
    if (a < -K2 || K2 < a) return zero;
    f32 t = self->angle;
    f32 p = func_0057D1F0(t) * self->scale;
    f32 u = p + func_0057D2B8(t) * self->span;
    if (K3 < u) return zero;
    if (u < -K3) return zero;
    z *= KZ;
    f32 r = func_0057D2B8(u * KU);
    r *= func_0057D1F0(z);
    return r * self->gain;
}
