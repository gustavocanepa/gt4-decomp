extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mInputNumberFace__construct(void *obj);
extern "C" void mWidgetHandle__initRetained(void *arg0, void *arg1);

extern "C" void mInputNumberFace__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x124, 4, "RefCounter");
    mInputNumberFace__construct(s0);
    void *local = s0;
    mWidgetHandle__initRetained(s1, &local);
}
