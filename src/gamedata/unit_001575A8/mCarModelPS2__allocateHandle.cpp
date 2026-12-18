extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mCarModelPS2__construct(void *obj);
extern "C" void mCarModelHandle__initRetained(void *arg0, void *arg1);

extern "C" void mCarModelPS2__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xA60, 4, "RefCounter");
    mCarModelPS2__construct(s0);
    void *local = s0;
    mCarModelHandle__initRetained(s1, &local);
}
