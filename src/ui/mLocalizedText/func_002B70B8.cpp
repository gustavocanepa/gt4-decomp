extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mLocalizedText__structor_0(void *obj);
extern "C" void RefHandle__initRetained(void *arg0, void *arg1);

extern "C" void func_002B70B8(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x10, 4, "RefCounter");
    mLocalizedText__structor_0(s0);
    void *local = s0;
    RefHandle__initRetained(s1, &local);
}
