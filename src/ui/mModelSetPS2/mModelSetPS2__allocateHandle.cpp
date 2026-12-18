extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mModelSetPS2__construct(void *obj);
extern "C" void RefHandle__initRetained_0021B5A0(void *arg0, void *arg1);

extern "C" void mModelSetPS2__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x10, 4, "RefCounter");
    mModelSetPS2__construct(s0);
    void *local = s0;
    RefHandle__initRetained_0021B5A0(s1, &local);
}
