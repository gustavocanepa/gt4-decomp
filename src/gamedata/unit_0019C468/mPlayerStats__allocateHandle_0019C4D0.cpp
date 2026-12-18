extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mPlayerStats__construct_0019C3C0(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mPlayerStats__allocateHandle_0019C4D0(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x110, 4, "RefCounter");
    mPlayerStats__construct_0019C3C0(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
