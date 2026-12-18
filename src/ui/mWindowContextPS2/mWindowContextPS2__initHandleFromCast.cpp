extern "C" void mWindowContextHandle__initRetained(void *arg0, void *arg1);
extern "C" void mWindowContextPS2__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mWindowContextPS2__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mWindowContextHandle__initRetained(s0, &local);
    mWindowContextPS2__tryAssignHandle(s0, s1);
}
