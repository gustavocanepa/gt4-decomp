extern "C" void mDBoxHandle__initRetained(void *arg0, void *arg1);
extern "C" void mVBox__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mVBox__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mDBoxHandle__initRetained(s0, &local);
    mVBox__tryAssignHandle(s0, s1);
}
