extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mNetConfPS2__construct_002749C8(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mNetConfPS2__allocateHandle_00221E78(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x470, 4, "RefCounter");
    mNetConfPS2__construct_002749C8(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
