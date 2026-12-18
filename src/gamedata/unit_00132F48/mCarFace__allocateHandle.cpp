extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mCarFace__construct(void *obj);
extern "C" void mWidgetHandle__initRetained(void *arg0, void *arg1);

extern "C" void mCarFace__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x2BC, 4, "RefCounter");
    mCarFace__construct(s0);
    void *local = s0;
    mWidgetHandle__initRetained(s1, &local);
}
