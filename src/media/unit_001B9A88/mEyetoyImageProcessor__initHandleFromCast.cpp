extern "C" void RefHandle__initRetained_00309348(void *arg0, void *arg1);
extern "C" void mEyetoyImageProcessor__tryAssignHandle(void *arg0, void *arg1);

extern "C" void mEyetoyImageProcessor__initHandleFromCast(void *arg0, void *arg1) {
    void *s0 = arg0;
    void *s1 = arg1;
    int local = 0;
    RefHandle__initRetained_00309348(s0, &local);
    mEyetoyImageProcessor__tryAssignHandle(s0, s1);
}
