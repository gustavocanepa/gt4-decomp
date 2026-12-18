extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mModelMotion__structor_0(void *obj);
extern "C" void RefHandle__initRetained_0028BBD8(void *arg0, void *arg1);

extern "C" void func_0021B480(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x24, 4, "RefCounter");
    mModelMotion__structor_0(s0);
    void *local = s0;
    RefHandle__initRetained_0028BBD8(s1, &local);
}
