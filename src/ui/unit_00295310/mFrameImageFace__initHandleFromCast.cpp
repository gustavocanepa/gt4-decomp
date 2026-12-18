extern "C" void mImageFaceHandle__initRetained(void *arg0, void *arg1);
extern "C" void mFrameImageFace__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mFrameImageFace__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mImageFaceHandle__initRetained(s0, &local);
    mFrameImageFace__tryAssignHandle(s0, s1);
}
