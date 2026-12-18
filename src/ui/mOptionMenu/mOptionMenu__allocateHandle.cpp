extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mOptionMenu__construct(void *obj);
extern "C" void mFBoxHandle__initRetained(void *arg0, void *arg1);

extern "C" void mOptionMenu__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x120, 4, "RefCounter");
    mOptionMenu__construct(s0);
    void *local = s0;
    mFBoxHandle__initRetained(s1, &local);
}
