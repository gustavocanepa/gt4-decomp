extern "C" void mScrollableHandle__initRetained(void *arg0, void *arg1);
extern "C" void mTextBoxFace__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mTextBoxFace__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mScrollableHandle__initRetained(s0, &local);
    mTextBoxFace__tryAssignHandle(s0, s1);
}
