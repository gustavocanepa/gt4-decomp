/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Obj;
extern "C" float engine__readFloatAt0x4(Obj *o) throw();
extern "C" float engine__readFloatAt0xC(Obj *o) throw();
static inline float fabs_s(float x) {
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern "C" float func_0044FD40(Obj *o, float x) {
    float a = fabs_s(x);
    if (a <= engine__readFloatAt0x4(o)) return 0.0f;
    if (engine__readFloatAt0xC(o) <= a) return 1.0f;
    float lo = engine__readFloatAt0x4(o);
    float hi = engine__readFloatAt0xC(o);
    return (a - lo) / (hi - engine__readFloatAt0x4(o));
}
