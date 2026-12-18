extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mFinalizeEvent__construct(void *obj, void *arg1, void *arg2);
extern "C" void mEventHandle__initRetained(void *arg0, void *arg1);

extern "C" void mFinalizeEvent__allocateHandle(void *arg0, void *arg1, void *arg2) {
    void *s3 = arg0;
    void *s2 = arg1;
    void *s1 = arg2;
    void *s0 = adhoc__allocateAligned(0x20, 4, "RefCounter");
    mFinalizeEvent__construct(s0, s2, s1);
    void *local = s0;
    mEventHandle__initRetained(s3, &local);
}
