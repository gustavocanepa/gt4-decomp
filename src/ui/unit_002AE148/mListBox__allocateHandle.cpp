extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mListBox__construct(void *obj);
extern "C" void mScrollableHandle__initRetained(void *arg0, void *arg1);

extern "C" void mListBox__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x158, 4, "RefCounter");
    mListBox__construct(s0);
    void *local = s0;
    mScrollableHandle__initRetained(s1, &local);
}
