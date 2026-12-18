extern "C" void mRenderContextHandle__destroy(void *, int) throw();
extern "C" void mRenderContext__initHandleFromCast(void *, void *) throw();
extern "C" void func_00230F28(void *, void *);
extern "C" void mRootWindowHandle__destroy(void *, int);
extern "C" void mRootWindow__initHandleFromCast(void *, void *);
extern "C" void MRenderContext__setMousePositionOnFocus(void *unused, void *source, int n, void *name) {
    void *buf[4];
    void *v = 0;
    if (n > 0) {
        mRootWindow__initHandleFromCast(buf, name);
        v = buf[0];
        mRootWindowHandle__destroy(buf, 2);
    }
    mRenderContext__initHandleFromCast(buf, source);
    func_00230F28(buf[0], v);
    mRenderContextHandle__destroy(buf, 2);
}
