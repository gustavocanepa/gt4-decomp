extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mHBox__construct(void *obj);
extern "C" void mDBoxHandle__initRetained(void *arg0, void *arg1);

extern "C" void mHBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xD0, 4, "RefCounter");
    mHBox__construct(s0);
    void *local = s0;
    mDBoxHandle__initRetained(s1, &local);
}
