/* Converts the two values read through the handle (scaled by pi/2, offset by 0x1.89300ep-1,
 * clamped at zero) and writes them, scaled by 0x1.666666p-3, through the two output accessors.
 * The meanings of the four handle accessors are not known yet. */
typedef float f32;
union I { int i; float f; };
struct Obj { I h; };
extern "C" {
f32 *func_00385BB8(int handle);
f32 *func_00385BC8(int handle);
f32 *func_00385C38(int handle);
f32 *func_00385C48(int handle);
}
static inline f32 maxf(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
extern "C" void func_004053A8(Obj *o) {
    f32 a = *func_00385BB8(o->h.i) * 0x1.921fb4p+0f - 0x1.89300ep-1f;
    f32 b = *func_00385BC8(o->h.i) * 0x1.921fb4p+0f - 0x1.89300ep-1f;
    *func_00385C38(o->h.i) = maxf(a, 0.0f) * 0x1.666666p-3f;
    *func_00385C48(o->h.i) = maxf(b, 0.0f) * 0x1.666666p-3f;
}
