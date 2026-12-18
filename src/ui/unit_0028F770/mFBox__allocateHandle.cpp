extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mFBox__construct(void *obj);
extern "C" void mBoxHandle__initRetained(void *arg0, void *arg1);

extern "C" void mFBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xC0, 4, "RefCounter");
    mFBox__construct(s0);
    void *local = s0;
    mBoxHandle__initRetained(s1, &local);
}
