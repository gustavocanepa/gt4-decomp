extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mPlayerStats__construct_0019C360(void *obj, void *arg1);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mPlayerStats__allocateHandle_0019C468(void *arg0, void *arg1) {
    void *s2 = arg0;
    void *s1 = arg1;
    void *s0 = adhoc__allocateAligned(0x110, 4, "RefCounter");
    mPlayerStats__construct_0019C360(s0, s1);
    void *local = s0;
    RefHandle__initRetained_00309348(s2, &local);
}
