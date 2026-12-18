extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void hBuiltinAttribute__structor_0(void *obj, void *arg1, void *arg2, void *arg3);
extern "C" void RefHandle__initRetained_00323B30(void *arg0, void *arg1);

extern "C" void func_0032C778(void *arg0, void *arg1, void *arg2, void *arg3) {
    void *s4 = arg0;
    void *s3 = arg1;
    void *s2 = arg2;
    void *s1 = arg3;
    void *s0 = adhoc__allocateAligned(0x14, 4, "RefCounter");
    hBuiltinAttribute__structor_0(s0, s3, s2, s1);
    void *local = s0;
    RefHandle__initRetained_00323B30(s4, &local);
}
