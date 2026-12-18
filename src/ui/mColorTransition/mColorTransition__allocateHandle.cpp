extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mColorTransition__construct(void *obj);
extern "C" void mTransitionHandle__initRetained(void *arg0, void *arg1);

extern "C" void mColorTransition__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x38, 4, "RefCounter");
    mColorTransition__construct(s0);
    void *local = s0;
    mTransitionHandle__initRetained(s1, &local);
}
