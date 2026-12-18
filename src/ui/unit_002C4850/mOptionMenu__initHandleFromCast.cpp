extern "C" void mFBoxHandle__initRetained(void *arg0, void *arg1);
extern "C" void mOptionMenu__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mOptionMenu__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mFBoxHandle__initRetained(s0, &local);
    mOptionMenu__tryAssignHandle(s0, s1);
}
