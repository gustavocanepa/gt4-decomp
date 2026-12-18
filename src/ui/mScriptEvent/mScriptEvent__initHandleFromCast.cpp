extern "C" void mEventHandle__initRetained(void *arg0, void *arg1);
extern "C" void mScriptEvent__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mScriptEvent__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mEventHandle__initRetained(s0, &local);
    mScriptEvent__tryAssignHandle(s0, s1);
}
