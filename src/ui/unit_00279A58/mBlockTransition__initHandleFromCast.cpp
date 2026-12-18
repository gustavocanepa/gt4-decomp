extern "C" void mTransitionHandle__initRetained(void *arg0, void *arg1);
extern "C" void mBlockTransition__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mBlockTransition__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mTransitionHandle__initRetained(s0, &local);
    mBlockTransition__tryAssignHandle(s0, s1);
}
