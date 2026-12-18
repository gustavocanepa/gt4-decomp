extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mGpb__construct_0029D678(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mGpb__allocateHandle_0029D798(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x18, 4, "RefCounter");
    mGpb__construct_0029D678(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
