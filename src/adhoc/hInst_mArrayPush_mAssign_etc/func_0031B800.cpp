extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mFloatConst__structor_0(void *obj, float arg1);
extern "C" void RefHandle__initRetained_002FB190(void *arg0, void *arg1);

extern "C" void func_0031B800(void *arg0, float fparg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xC, 4, "RefCounter");
    mFloatConst__structor_0(s0, fparg0);
    void *local = s0;
    RefHandle__initRetained_002FB190(s1, &local);
}
