extern "C" void mBoxHandle__initRetained(void *arg0, void *arg1);
extern "C" void mMBox__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mMBox__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mBoxHandle__initRetained(s0, &local);
    mMBox__tryAssignHandle(s0, s1);
}
