extern "C" void mCompositeHandle__initRetained(void *arg0, void *arg1);
extern "C" void mScrollWindow__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mScrollWindow__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mCompositeHandle__initRetained(s0, &local);
    mScrollWindow__tryAssignHandle(s0, s1);
}
