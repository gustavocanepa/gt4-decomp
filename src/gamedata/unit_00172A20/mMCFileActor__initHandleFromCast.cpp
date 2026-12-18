extern "C" void mFadeActorHandle__initRetained(void *arg0, void *arg1);
extern "C" void mMCFileActor__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mMCFileActor__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mFadeActorHandle__initRetained(s0, &local);
    mMCFileActor__tryAssignHandle(s0, s1);
}
