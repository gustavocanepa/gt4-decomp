extern "C" void mEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mCrossingEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mCrossingEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mEventHandle__initRetained(s0, &local);
    mCrossingEvent__tryAssignHandle(s0, s1);
}
