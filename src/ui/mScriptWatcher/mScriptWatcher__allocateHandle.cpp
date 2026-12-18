extern "C" void *adhoc__allocateAligned(int size, int align, const char *name);
extern "C" void mScriptWatcher__construct(void *obj);
extern "C" void mWatcherHandle__initRetained(void *arg0, void *arg1);

extern "C" void mScriptWatcher__allocateHandle(void *arg0) {
    void *s1 = arg0;
    void *s0 = adhoc__allocateAligned(0x28, 4, "RefCounter");
    mScriptWatcher__construct(s0);
    void *local = s0;
    mWatcherHandle__initRetained(s1, &local);
}
