extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mRequire__construct(void *obj);
extern "C" void *RefHandle__initRetained_002FB190(void *arg0, void *arg1);

extern "C" void *mRequire__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x8, 4, "RefCounter");
    mRequire__construct(s0);
    void *local = s0;
    return RefHandle__initRetained_002FB190(s1, &local);
}
