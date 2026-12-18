extern "C" void mButtonEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mButtonReleaseEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mButtonReleaseEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mButtonEventHandle__initRetained(s0, &local);
    mButtonReleaseEvent__tryAssignHandle(s0, s1);
}
