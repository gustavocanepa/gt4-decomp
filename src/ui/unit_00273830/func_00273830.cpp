extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mImagePS2__structor_0(void *obj);
extern "C" void RefHandle__initRetained_002106E0(void *arg0, void *arg1);

extern "C" void func_00273830(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x24, 4, "RefCounter");
    mImagePS2__structor_0(s0);
    void *local = s0;
    RefHandle__initRetained_002106E0(s1, &local);
}
