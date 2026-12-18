extern "C" void mCrossingEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mLeaveEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mLeaveEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mCrossingEventHandle__initRetained(s0, &local);
    mLeaveEvent__tryAssignHandle(s0, s1);
}
