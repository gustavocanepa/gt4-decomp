extern "C" void mImageFaceHandle__destroy(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void mFrameImageFaceHandle__destroy(void *arg0, int arg1) {
    mImageFaceHandle__destroy(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
