extern "C" void mWatcherHandle__initRetained(void *arg0, void *arg1);
extern "C" void mScriptWatcher__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mScriptWatcher__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mWatcherHandle__initRetained(s0, &local);
    mScriptWatcher__tryAssignHandle(s0, s1);
}
