extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mOSKeyboard__construct(void *obj);
extern "C" void RefHandle__initRetained(void *arg0, void *arg1);

extern "C" void mOSKeyboard__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x68, 4, "RefCounter");
    mOSKeyboard__construct(s0);
    void *local = s0;
    RefHandle__initRetained(s1, &local);
}
