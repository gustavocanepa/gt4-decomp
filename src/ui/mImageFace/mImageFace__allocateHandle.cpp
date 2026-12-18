extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mImageFace__construct(void *obj);
extern "C" void mColorFaceHandle__initRetained(void *arg0, void *arg1);

extern "C" void mImageFace__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0xF0, 4, "RefCounter");
    mImageFace__construct(s0);
    void *local = s0;
    mColorFaceHandle__initRetained(s1, &local);
}
