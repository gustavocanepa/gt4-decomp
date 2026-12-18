extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mFrameImageFace__construct(void *obj);
extern "C" void mImageFaceHandle__initRetained(void *arg0, void *arg1);

extern "C" void mFrameImageFace__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x138, 4, "RefCounter");
    mFrameImageFace__construct(s0);
    void *local = s0;
    mImageFaceHandle__initRetained(s1, &local);
}
