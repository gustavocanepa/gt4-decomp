extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMemoryCardManager__structor_1(void *obj, void *arg1, void *arg2);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void func_0017CA80(void *arg0, void *arg1, void *arg2) {
    void *s3 = arg0;
    void *s2 = arg1;
    void *s1 = arg2;
    void *s0 = adhoc__allocateAligned(0x34, 4, "RefCounter");
    mMemoryCardManager__structor_1(s0, s2, s1);
    void *local = s0;
    RefHandle__initRetained_00309348(s3, &local);
}
