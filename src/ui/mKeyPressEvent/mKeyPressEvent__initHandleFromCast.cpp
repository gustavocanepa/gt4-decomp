extern "C" void mKeyEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mKeyPressEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mKeyPressEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mKeyEventHandle__initRetained(s0, &local);
    mKeyPressEvent__tryAssignHandle(s0, s1);
}
