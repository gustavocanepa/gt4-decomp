extern "C" void mCrossingEventHandle__destroy(void *arg0, int arg1);
extern "C" void func_005C1628(void *arg0);

extern "C" void mFocusEnterEventHandle__destroy(void *arg0, int arg1) {
    mCrossingEventHandle__destroy(arg0, 0);
    if (arg1 & 1) {
        return func_005C1628(arg0);
    }
}
