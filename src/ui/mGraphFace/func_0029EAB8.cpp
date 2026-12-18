extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mGraphFace__structor_0(void *obj);
extern "C" void mColorFaceHandle__initRetained(void *arg0, void *arg1);

extern "C" void func_0029EAB8(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x8C4, 4, "RefCounter");
    mGraphFace__structor_0(s0);
    void *local = s0;
    mColorFaceHandle__initRetained(s1, &local);
}
