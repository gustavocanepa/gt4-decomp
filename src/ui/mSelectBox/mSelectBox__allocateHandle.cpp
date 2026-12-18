extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mSelectBox__construct(void *obj);
extern "C" void mScrollableHandle__initRetained(void *arg0, void *arg1);

extern "C" void mSelectBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xFC, 4, "RefCounter");
    mSelectBox__construct(s0);
    void *local = s0;
    mScrollableHandle__initRetained(s1, &local);
}
