extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mColorObject__construct_002043F8(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mColorObject__allocateHandle_00204500(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x20, 4, "RefCounter");
    mColorObject__construct_002043F8(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
