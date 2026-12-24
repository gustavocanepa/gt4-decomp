/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Reads two angles from the object's handle (00385BB8, 00385BC8), scales them by pi/2, subtracts a
   threshold of 44 degrees (in radians), clamps the result at zero and writes it scaled by 0.175 to the two
   outputs at 00385C38 and 00385C48. */
static inline float max_s(float a, float b) {
    float r;
    __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

struct Obj { void *p0; };

extern "C" float *func_00385BB8(void *);
extern "C" float *func_00385BC8(void *);
extern "C" float *func_00385C38(void *);
extern "C" float *func_00385C48(void *);

extern "C" void func_004053A8(Obj *o)
{
    const float k = 1.5707963f;
    const float threshold = 0x1.89300ep-1f;
    const float gain = 0.175f;
    float a = *func_00385BB8(o->p0) * k - threshold;
    float b = *func_00385BC8(o->p0) * k - threshold;
    *func_00385C38(o->p0) = max_s(a, 0.0f) * gain;
    *func_00385C48(o->p0) = max_s(b, 0.0f) * gain;
}
