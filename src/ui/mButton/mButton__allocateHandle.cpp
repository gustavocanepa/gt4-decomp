extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mButton__construct(void *obj);
extern "C" void mCompositeHandle__initRetained(void *arg0, void *arg1);

extern "C" void mButton__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xB4, 4, "RefCounter");
    mButton__construct(s0);
    void *local = s0;
    mCompositeHandle__initRetained(s1, &local);
}
