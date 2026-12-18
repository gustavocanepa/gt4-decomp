extern "C" void mWindowEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mMotionEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mMotionEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mWindowEventHandle__initRetained(s0, &local);
    mMotionEvent__tryAssignHandle(s0, s1);
}
