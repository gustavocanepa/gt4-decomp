extern "C" void mStreamHandle__initRetained(void *arg0, void *arg1);
extern "C" void mModelStream__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mModelStream__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mStreamHandle__initRetained(s0, &local);
    mModelStream__tryAssignHandle(s0, s1);
}
