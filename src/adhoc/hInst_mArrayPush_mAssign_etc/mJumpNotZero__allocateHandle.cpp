extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mJumpNotZero__construct(void *obj, void *arg1);
extern "C" void *RefHandle__initRetained_002FB190(void *arg0, void *arg1);

extern "C" void *mJumpNotZero__allocateHandle(void *arg0, void *arg1) {
    void *s2 = arg0;
    void *s1 = arg1;
    void *s0 = adhoc__allocateAligned(0xC, 4, "RefCounter");
    mJumpNotZero__construct(s0, s1);
    void *local = s0;
    return RefHandle__initRetained_002FB190(s2, &local);
}
