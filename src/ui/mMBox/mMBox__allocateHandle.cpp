extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMBox__construct(void *obj);
extern "C" void mBoxHandle__initRetained(void *arg0, void *arg1);

extern "C" void mMBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xCC, 4, "RefCounter");
    mMBox__construct(s0);
    void *local = s0;
    mBoxHandle__initRetained(s1, &local);
}
