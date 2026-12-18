extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mSliderBar__construct(void *obj);
extern "C" void mFBoxHandle__initRetained(void *arg0, void *arg1);

extern "C" void mSliderBar__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x110, 4, "RefCounter");
    mSliderBar__construct(s0);
    void *local = s0;
    mFBoxHandle__initRetained(s1, &local);
}
