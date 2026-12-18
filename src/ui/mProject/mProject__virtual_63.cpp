/* compiler: ee-gcc2.96-no-strict-aliasing */
struct S;
struct VEntry { short delta; short index; void (*fn)(void *, S *); };
struct S { int pad0; VEntry *vt; };

extern "C" int ui__readWordAt0xA4_00206868(S *);
extern "C" int ui__readWordAt0x5C_0025C300(S *);
extern "C" void mSceneViewFace__noOp(void);
extern "C" void func_00229DC8(S *) throw();

extern "C" void mProject__virtual_63(S *self) {
    mSceneViewFace__noOp();
    S *p = (S *)ui__readWordAt0xA4_00206868(self);
    if (p != 0) {
        do {
            VEntry *e = &self->vt[95];
            e->fn((char *)self + e->delta, p);
            p = (S *)ui__readWordAt0x5C_0025C300(p);
        } while (p != 0);
    }
    func_00229DC8(self);
}
