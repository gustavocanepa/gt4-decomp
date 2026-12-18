extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMemoryCardPlayList__construct(void *obj, void *arg1);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mMemoryCardPlayList__allocateHandle(void *arg0, void *arg1) {
    void *s2 = arg0;
    void *s1 = arg1;
    void *s0 = adhoc__allocateAligned(0x1C, 4, "RefCounter");
    mMemoryCardPlayList__construct(s0, s1);
    void *local = s0;
    RefHandle__initRetained_00309348(s2, &local);
}
