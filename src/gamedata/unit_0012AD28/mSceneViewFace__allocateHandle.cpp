extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mSceneViewFace__construct(void *obj);
extern "C" void mWidgetHandle__initRetained(void *arg0, void *arg1);

extern "C" void mSceneViewFace__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xC0, 4, "RefCounter");
    mSceneViewFace__construct(s0);
    void *local = s0;
    mWidgetHandle__initRetained(s1, &local);
}
