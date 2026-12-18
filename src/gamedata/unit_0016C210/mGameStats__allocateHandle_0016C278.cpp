extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mGameStats__construct_0016C168(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mGameStats__allocateHandle_0016C278(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x110, 4, "RefCounter");
    mGameStats__construct_0016C168(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
