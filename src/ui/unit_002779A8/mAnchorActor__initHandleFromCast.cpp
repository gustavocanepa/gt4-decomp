extern "C" void mActorHandle__initRetained(void *arg0, void *arg1);
extern "C" void mAnchorActor__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mAnchorActor__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    mActorHandle__initRetained(s0, &local);
    mAnchorActor__tryAssignHandle(s0, s1);
}
