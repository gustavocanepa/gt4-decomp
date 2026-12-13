/* compiler: ee-gcc2.96-nosched1 */
/* Resets a microphone/sound-source object: clears m4 and mode, installs the vtable D_0067E260, copies the
 * cleared m4 (read back as a float, 0.0) into the five float fields, calls func_0039A530(self, 0, pi/2, 0, 0, 0)
 * and tail-calls func_0039A550(self, 1.0). Built with the nosched1 profile: with the first scheduling pass off,
 * the stores and argument setup come out in source order as in retail. Field names are placeholders. */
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
    func_0039A530(self, 0, 0x1.921FB4p+0f, v, v, v);
    return func_0039A550(self, 1.0f);
}
