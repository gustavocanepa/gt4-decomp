extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mBox__construct(void *obj);
extern "C" void mCompositeHandle__initRetained(void *arg0, void *arg1);

extern "C" void mBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xC0, 4, "RefCounter");
    mBox__construct(s0);
    void *local = s0;
    mCompositeHandle__initRetained(s1, &local);
}
