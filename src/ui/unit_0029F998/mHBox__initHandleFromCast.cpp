extern "C" void mDBoxHandle__initRetained(void *arg0, void *arg1);
extern "C" void mHBox__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mHBox__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mDBoxHandle__initRetained(s0, &local);
    mHBox__tryAssignHandle(s0, s1);
}
