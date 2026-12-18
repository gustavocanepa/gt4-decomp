extern "C" void mRenderContextHandle__initRetained(void *arg0, void *arg1);
extern "C" void mRenderContextPS2__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mRenderContextPS2__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mRenderContextHandle__initRetained(s0, &local);
    mRenderContextPS2__tryAssignHandle(s0, s1);
}
