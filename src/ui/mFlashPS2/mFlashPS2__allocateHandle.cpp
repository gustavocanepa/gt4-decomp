extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mFlashPS2__construct(void *obj);
extern "C" void RefHandle__initRetained_00291018(void *arg0, void *arg1);

extern "C" void mFlashPS2__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x20, 4, "RefCounter");
    mFlashPS2__construct(s0);
    void *local = s0;
    RefHandle__initRetained_00291018(s1, &local);
}
