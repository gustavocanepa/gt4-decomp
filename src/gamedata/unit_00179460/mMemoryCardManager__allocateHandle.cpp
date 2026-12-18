extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mMemoryCardManager__construct(void *obj);
extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);

extern "C" void mMemoryCardManager__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x34, 4, "RefCounter");
    mMemoryCardManager__construct(s0);
    void *local = s0;
    RefHandle__initRetained_00309348(s1, &local);
}
