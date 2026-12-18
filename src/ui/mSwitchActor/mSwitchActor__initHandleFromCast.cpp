extern "C" void mActorHandle__initRetained(void *arg0, void *arg1);
extern "C" void mSwitchActor__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mSwitchActor__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mActorHandle__initRetained(s0, &local);
    mSwitchActor__tryAssignHandle(s0, s1);
}
