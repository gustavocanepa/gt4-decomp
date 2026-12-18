extern "C" void mColorFaceHandle__initRetained(void *arg0, void *arg1);
extern "C" void mGraphFace__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mGraphFace__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mColorFaceHandle__initRetained(s0, &local);
    mGraphFace__tryAssignHandle(s0, s1);
}
