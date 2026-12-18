extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);
extern "C" void mActor__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mActor__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    RefHandle__initRetained_00309348(s0, &local);
    mActor__tryAssignHandle(s0, s1);
}
