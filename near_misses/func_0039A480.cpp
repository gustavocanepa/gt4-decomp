/* NOT MATCHING: 14 of 29 instructions differ. Not part of the build. */
/* D87: the do { } while (0) wrapper(s) here change the code: as a plain block, plain statements or an
 * inline function the draft is 20 of 29 (the rules count that figure). */
struct Mic {
    int mode;
    union { int i; float f; } m4;
    float m8, mC, m10, m14, m18;
    void *vtbl;
};
extern char D_0067E260[];
extern "C" void func_0039A530(Mic *, int, float, float, float, float);
extern "C" float func_0039A550(Mic *, float);

extern "C" float func_0039A480(Mic *self) {
    self->m4.i = 0;
    self->vtbl = D_0067E260;
    self->mode = 0;
    float v = self->m4.f;
    self->m8 = v;
    self->mC = v;
    self->m10 = v;
    self->m14 = v;
    self->m18 = v;
    do { func_0039A530(self, 0, 0x1.921FB4p+0f, v, v, v); } while (0);
    return func_0039A550(self, 1.0f);
}
